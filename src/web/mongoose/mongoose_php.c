#define _GNU_SOURCE
#include "../../daemoncraft.h"

#define FILE_VERS "1.0.1"

#define TIMEOUT_MS 30000
#define MAX_REPLY (8 * 1024 * 1024)

enum
{
  FCGI_BEGIN = 1,
  FCGI_END = 3,
  FCGI_PARAMS = 4,
  FCGI_STDIN = 5,
  FCGI_STDOUT = 6,
  FCGI_STDERR = 7
};

static char s_root[PATH_MAX];

struct php_req
{
  unsigned long client_id;
  struct mg_iobuf out;
  uint64_t deadline;
  bool head, close, done;
};

static void fcgi_record(struct mg_connection *b, int type, const void *data, size_t len)
{
  uint8_t h[8] = {1, (uint8_t) type, 0, 1, (uint8_t) (len >> 8), (uint8_t) len, 0, 0};
  mg_send(b, h, sizeof(h));

  if (len > 0) mg_send(b, data, len);
}

static void fcgi_stream(struct mg_connection *b, int type, const char *p, size_t len)
{
  while (len > 0)
  {
    size_t n = len > 65528 ? 65528 : len;
    fcgi_record(b, type, p, n);
    p += n, len -= n;
  }

  fcgi_record(b, type, NULL, 0);
}

static void param(struct mg_iobuf *io, const char *name, const char *val, size_t vlen)
{
  size_t lens[2] = {strlen(name), vlen};

  for (int i = 0; i < 2; i++)
  {
    uint8_t x[4];
    MG_STORE_BE32(x, lens[i] | 0x80000000UL);

    if (lens[i] < 128) x[0] = (uint8_t) lens[i];

    mg_iobuf_add(io, io->len, x, lens[i] < 128 ? 1 : 4);
  }

  mg_iobuf_add(io, io->len, name, lens[0]);
  mg_iobuf_add(io, io->len, val, vlen);
}

static void param_s(struct mg_iobuf *io, const char *name, const char *val)
{
  param(io, name, val, strlen(val));
}

static void send_request(struct mg_connection *b, struct mg_connection *c, struct mg_http_message *hm, const char *script)
{
  struct mg_iobuf p = {NULL, 0, 0, 512};
  char file[PATH_MAX * 2], buf[256];
  uint8_t begin[8] = {0, 1, 0, 0, 0, 0, 0, 0};

  mg_snprintf(file, sizeof(file), "%s%s", s_root, script);
  param_s(&p, "GATEWAY_INTERFACE", "CGI/1.1");
  param_s(&p, "REDIRECT_STATUS", "200");
  param_s(&p, "DOCUMENT_ROOT", s_root);
  param_s(&p, "SCRIPT_FILENAME", file);
  param_s(&p, "SCRIPT_NAME", script);
  param(&p, "REQUEST_METHOD", hm->method.buf, hm->method.len);
  param(&p, "SERVER_PROTOCOL", hm->proto.buf, hm->proto.len);
  param(&p, "QUERY_STRING", hm->query.buf, hm->query.len);
  param(&p, "REQUEST_URI", hm->uri.buf, hm->query.len ? (size_t) (hm->query.buf + hm->query.len - hm->uri.buf) : hm->uri.len);
  mg_snprintf(buf, sizeof(buf), "%lu", (unsigned long) hm->body.len);
  param_s(&p, "CONTENT_LENGTH", buf);
  mg_snprintf(buf, sizeof(buf), "%M", mg_print_ip, &c->rem);
  param_s(&p, "REMOTE_ADDR", buf);
  mg_snprintf(buf, sizeof(buf), "%u", mg_ntohs(c->loc.port));
  param_s(&p, "SERVER_PORT", buf);

  for (int i = 0; i < MG_MAX_HTTP_HEADERS && hm->headers[i].name.len; i++) {
    struct mg_str k = hm->headers[i].name, v = hm->headers[i].value;
    char name[128] = "HTTP_";
    size_t j;
    if (mg_strcasecmp(k, mg_str("Content-Type")) == 0) {
      param(&p, "CONTENT_TYPE", v.buf, v.len);
      continue;
    }

    if
    (
      mg_strcasecmp(k, mg_str("Content-Length")) == 0 ||
      mg_strcasecmp(k, mg_str("Proxy")) == 0 || k.len > sizeof(name) - 6 ||
      memchr(k.buf, '_', k.len) != NULL
    ) continue;

    for (j = 0; j < k.len; j++)
    {
      char ch = k.buf[j];

      if (ch >= 'a' && ch <= 'z') ch = (char) (ch - 'a' + 'A');

      name[5 + j] = ch == '-' ? '_' : ch;
    }

    name[5 + j] = '\0';
    param(&p, name, v.buf, v.len);
  }

  fcgi_record(b, FCGI_BEGIN, begin, sizeof(begin));
  fcgi_stream(b, FCGI_PARAMS, (char *) p.buf, p.len);
  fcgi_stream(b, FCGI_STDIN, hm->body.buf, hm->body.len);
  mg_iobuf_free(&p);
}

static struct mg_connection *find_conn(struct mg_mgr *mgr, unsigned long id)
{
  struct mg_connection *c = mgr->conns;
  while (c != NULL && c->id != id) c = c->next;
  return c;
}

static void send_reply(struct mg_connection *c, struct php_req *r)
{
  struct mg_str all = mg_str_n((char *) r->out.buf, r->out.len);
  struct mg_iobuf hdrs = {NULL, 0, 0, 512};
  int status = 0;
  bool location = false;
  size_t i = 0;

  for (;;)
  {
    size_t start = i, len;
    while (i < all.len && all.buf[i] != '\n') i++;

    if (i >= all.len)
    {
      mg_http_reply(c, 502, "", "Bad response from PHP\n");
      mg_iobuf_free(&hdrs);
      return;
    }

    len = i++ - start;

    if (len > 0 && all.buf[start + len - 1] == '\r') len--;

    if (len == 0) break;

    char *line = all.buf + start;

    if (len > 7 && strncasecmp(line, "Status:", 7) == 0)
    {
      status = atoi(line + 7);
      continue;
    }

    if
    (
      (len > 15 && strncasecmp(line, "Content-Length:", 15) == 0) ||
      (len > 11 && strncasecmp(line, "Connection:", 11) == 0) ||
      (len > 18 && strncasecmp(line, "Transfer-Encoding:", 18) == 0)
    ) continue;

    if (len > 9 && strncasecmp(line, "Location:", 9) == 0) location = true;

    mg_iobuf_add(&hdrs, hdrs.len, line, len);
    mg_iobuf_add(&hdrs, hdrs.len, "\r\n", 2);
  }

  if (status == 0) status = location ? 302 : 200;

  mg_printf(c, "HTTP/1.1 %d OK\r\n", status);
  mg_send(c, hdrs.buf, hdrs.len);
  mg_printf(c, "Content-Length: %lu\r\n\r\n", (unsigned long) (all.len - i));

  if (!r->head) mg_send(c, all.buf + i, all.len - i);

  c->pfn_data = NULL;

  if (r->close) c->is_draining = 1;

  mg_iobuf_free(&hdrs);
}

static void fpm_cb(struct mg_connection *b, int ev, void *ev_data)
{
  struct php_req *r = (struct php_req *) b->fn_data;
  
  if (ev == MG_EV_READ)
  {

    while (!r->done && b->recv.len >= 8)
    {
      uint8_t *h = b->recv.buf;
      size_t len = MG_LOAD_BE16(h + 4), total = 8 + len + h[6];

      if (b->recv.len < total) break;

      if (h[1] == FCGI_STDOUT)
      {
        if (r->out.len + len > MAX_REPLY)
        {
          b->is_closing = 1;
          return;
        }

        mg_iobuf_add(&r->out, r->out.len, h + 8, len);
      }

      else if (h[1] == FCGI_STDERR)
      {
        MG_ERROR(("PHP: %.*s", (int) len, (char *) h + 8));
      }

      else if (h[1] == FCGI_END)
      {
        struct mg_connection *c = find_conn(b->mgr, r->client_id);

        if (c != NULL) send_reply(c, r);

        r->done = true;
        b->is_closing = 1;
      }

      mg_iobuf_del(&b->recv, 0, total);
    }
  }

  else if (ev == MG_EV_POLL)
  {
    if
    (
      mg_millis() > r->deadline ||
      find_conn(b->mgr, r->client_id) == NULL
    ) b->is_closing = 1;
  }

  else if (ev == MG_EV_CLOSE)
  {
    struct mg_connection *c = find_conn(b->mgr, r->client_id);
    
    if (!r->done && c != NULL)
    {
      mg_http_reply(c, 502, "", "PHP-FPM failed or timed out\n");
    }

    mg_iobuf_free(&r->out);
    mg_free(r);
  }

  (void) ev_data;
}

static struct mg_connection *fpm_connect(struct mg_mgr *mgr, struct php_req *r)
{
  struct sockaddr_un sa = {.sun_family = AF_UNIX};
  struct mg_connection *b;
  int fd = socket(AF_UNIX, SOCK_STREAM | SOCK_NONBLOCK | SOCK_CLOEXEC, 0);
  snprintf(sa.sun_path, sizeof(sa.sun_path), "%s", fpm_path);

  if (fd < 0 || connect(fd, (struct sockaddr *) &sa, sizeof(sa)) != 0)
  {
    MG_ERROR(("%s: %s", fpm_path, strerror(errno)));

    if (fd >= 0) close(fd);

    return NULL;
  }

  if ((b = mg_wrapfd(mgr, fd, fpm_cb, r)) == NULL) close(fd);

  return b;
}

static void run_php(struct mg_connection *c, struct mg_http_message *hm, const char *script)
{
  struct php_req *r = (struct php_req *) mg_calloc(1, sizeof(*r));
  struct mg_connection *b = NULL;

  if (r != NULL)
  {
    r->client_id = c->id;
    r->out.align = 4096;
    r->deadline = mg_millis() + TIMEOUT_MS;
    r->head = mg_strcasecmp(hm->method, mg_str("HEAD")) == 0;
    struct mg_str *h = mg_http_get_header(hm, "Connection");

    r->close = h != NULL ? mg_strcasecmp(*h, mg_str("close")) == 0 : mg_strcasecmp(hm->proto, mg_str("HTTP/1.0")) == 0;

    b = fpm_connect(c->mgr, r);
  }

  if (b == NULL)
  {
    mg_free(r);
    mg_http_reply(c, 502, "", "Cannot connect to PHP-FPM\n");
  }

  else
  {
    send_request(b, c, hm, script);
  }
}

static bool is_php(const char *path)
{
  size_t n = strlen(path);
  return n >= 4 && strcasecmp(path + n - 4, ".php") == 0;
}

static void http_handler(struct mg_connection *c, int ev, void *ev_data)
{
  if (ev != MG_EV_HTTP_MSG) return;

  struct mg_http_message *hm = (struct mg_http_message *) ev_data;
  char path[1024], file[PATH_MAX * 2];
  struct stat st;

  int n = mg_url_decode(hm->uri.buf, hm->uri.len, path, sizeof(path) - 10, 0);

  if
  (
    n <= 0 ||
    path[0] != '/' ||
    strlen(path) != (size_t) n ||
    !mg_path_is_sane(mg_str(path))
  )
  {
    mg_http_reply(c, 400, "", "Bad request\n");
    return;
  }



  // API handler
  if (mg_strcmp(hm->method, mg_str("POST")) == 0 && strcmp(path, "/api/action") == 0)
  {
    if (hm->body.len == 0 || hm->body.len > 65536)
    {
      mg_http_reply(c, 400, "Content-Type: application/json\r\n", "{\"error\":\"bad payload\"}\n");
      return;
    }

    mg_http_reply(c, 200, "Content-Type: application/json\r\n", "{\"ok\":true}\n");
    return;

    TODO: // add the API
  }



  if (path[n - 1] == '/')
  {
    mg_snprintf(file, sizeof(file), "%s%sindex.php", s_root, path);

    if (stat(file, &st) == 0 && (size_t) n + sizeof("index.php") <= sizeof(path))
    {
      memcpy(path + n, "index.php", sizeof("index.php"));
    }
  }

  if (is_php(path))
  {
    mg_snprintf(file, sizeof(file), "%s%s", s_root, path);

    if (stat(file, &st) == 0 && S_ISREG(st.st_mode))
    {
      run_php(c, hm, path);
    }
    else
    {
      mg_http_reply(c, 404, "", "Not found\n");
    }
  }
  else if (strcasestr(path, ".php") != NULL)
  {
    mg_http_reply(c, 404, "", "Not found\n");
  }
  else
  {
    struct mg_http_serve_opts opts = {.root_dir = s_root};
    mg_http_serve_dir(c, hm, &opts);
  }
}

int mongoose(void)
{
  if (realpath(dmncrft_root,  s_root) == NULL)
  {
    perror(dmncrft_root);
    return -1;
  }

  if
  (
    dmncrft_root[0] == '\0' ||
    fpm_path[0] == '\0' ||
    listen_addr[0] == '\0'
  )
  {
    wrte_log("Missing config options:\n\n");

    if (dmncrft_root[0] == '\0') wrte_log("  dmncrft_root\n");
    if (fpm_path[0] == '\0') wrte_log(  "fpm_sock\n");
    if (listen_addr[0] == '\0') wrte_log("  listen\n");
    
    wrte_log("\n");
    return 0;
  }

  wrte_log
  (
    "Listen address: '%s'\n"
    "Web root: '%s'\n"
    "php sock: '%s'\n",
    listen_addr, dmncrft_root, fpm_path
  );

  struct mg_mgr mgr;

  mg_mgr_init(&mgr);

  if (mg_http_listen(&mgr, listen_addr, http_handler, NULL) == NULL) return -1;

  MG_INFO(("Serving %s on %s", s_root, listen_addr));

  for (;;)
  {
    mg_mgr_poll(&mgr, 100);
  }
}