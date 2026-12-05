#include "../daemoncraft.h"
/*
 * claude made working thing


 * mcm.c - look up a Minecraft version in Mojang's manifest and download its server jar.
 *
 * Build:  gcc -Wall -Wextra -o mcm mcm.c -lssl -lcrypto
 * Run:    ./mcm
 *
 * Flow:
 *   1. GET version_manifest_v2.json
 *   2. find the entry whose "id" matches the version you typed -> its "url"
 *   3. GET that per-version JSON -> downloads.server.url
 *   4. GET the jar and save it as server-<version>.jar
 *
 * JSON handling here is plain string scanning on purpose, to keep this
 * dependency-free. It relies on Mojang's compact formatting ("key":"value").
 * Swap in cJSON/jansson later if you want something sturdier.
 */

/*
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <openssl/bio.h>
#include <openssl/err.h>
#include <openssl/ssl.h>
#include <openssl/x509v3.h>
*/

#define MANIFEST_URL "https://launchermeta.mojang.com/mc/game/version_manifest_v2.json"

/* Split "https://host/path" into heap-allocated host and path. */
static int split_url(const char *url, char **host, char **path)
{
    const char *prefix = "https://";
    size_t plen = strlen(prefix);
    if (strncmp(url, prefix, plen) != 0)
        return -1;

    const char *h = url + plen;
    const char *slash = strchr(h, '/');
    if (!slash) {
        *host = strdup(h);
        *path = strdup("/");
    } else {
        *host = strndup(h, (size_t)(slash - h));
        *path = strdup(slash);
    }
    return (*host && *path) ? 0 : -1;
}

/*
 * HTTPS GET using OpenSSL BIOs. Returns a malloc'd body (NUL-terminated for
 * convenience, but binary-safe via *out_len) or NULL on failure.
 * We send HTTP/1.0 so the server doesn't use chunked transfer encoding.
 */
static unsigned char *https_get(const char *url, size_t *out_len)
{
  char *host = NULL, *path = NULL;
  SSL_CTX *ctx = NULL;
  BIO *bio = NULL;
  unsigned char *buf = NULL, *body = NULL;
  size_t len = 0, cap = 0;

  if (split_url(url, &host, &path) != 0)
  {
    fprintf(stderr, "bad url: %s\n", url);
    goto done;
  }

  ctx = SSL_CTX_new(TLS_client_method());
  if (!ctx) goto ssl_err;
  SSL_CTX_set_verify(ctx, SSL_VERIFY_PEER, NULL);
  if (SSL_CTX_set_default_verify_paths(ctx) != 1) goto ssl_err;

  bio = BIO_new_ssl_connect(ctx);
  if (!bio) goto ssl_err;

  SSL *ssl = NULL;
  BIO_get_ssl(bio, &ssl);
  SSL_set_tlsext_host_name(ssl, host);   /* SNI */
  SSL_set1_host(ssl, host);              /* certificate hostname check */

  char hostport[512];
  snprintf(hostport, sizeof hostport, "%s:443", host);
  BIO_set_conn_hostname(bio, hostport);

  if (BIO_do_connect(bio) <= 0) goto ssl_err;   /* TCP connect + TLS handshake */

  char req[2048];
  int n = 
    snprintf(req, sizeof req,
      "GET %s HTTP/1.0\r\n"
      "Host: %s\r\n"
      "User-Agent: mcm/0.1\r\n"
      "Accept: */*\r\n"
      "Connection: close\r\n\r\n",
      path, host
    );

  if (BIO_write(bio, req, n) != n) goto ssl_err;

  /* Read until the server closes the connection. */
  for (;;)
  {
    if (len + 4097 > cap)
    {
      cap = cap ? cap * 2 : 65536;
      unsigned char *tmp = realloc(buf, cap);
      if (!tmp) { perror("realloc"); goto done; }
      buf = tmp;
    }
    int r = BIO_read(bio, buf + len, 4096);
    if (r <= 0) break;
    len += (size_t)r;
  }
  if (!buf || len == 0) { fprintf(stderr, "empty response\n"); goto done; }
  buf[len] = '\0';

  /* Status line must say 200. */
  char *eol = strstr((char *)buf, "\r\n");
  if (!eol || !memmem(buf, (size_t)(eol - (char *)buf), " 200", 4)) {
      fprintf(stderr, "HTTP error: %.*s\n",
              eol ? (int)(eol - (char *)buf) : 40, buf);
      goto done;
  }

  /* Strip headers. */
  unsigned char *hdr_end = memmem(buf, len, "\r\n\r\n", 4);
  if (!hdr_end) { fprintf(stderr, "malformed response\n"); goto done; }
  hdr_end += 4;
  size_t body_len = len - (size_t)(hdr_end - buf);
  memmove(buf, hdr_end, body_len);
  buf[body_len] = '\0';

  *out_len = body_len;
  body = buf;
  buf = NULL;
  goto done;

ssl_err:
  ERR_print_errors_fp(stderr);
done:
  free(buf);
  free(host);
  free(path);
  BIO_free_all(bio);
  SSL_CTX_free(ctx);
  return body;
}

static const char *skip_ws(const char *p)
{
  while (*p == ' ' || *p == '\t' || *p == '\r' || *p == '\n') p++;
  return p;
}

/*
 * Find `"key"` followed by optional whitespace, ':', optional whitespace
 * (so both `"id":"x"` and `"id": "x"` work), searching from `start`.
 * Returns a pointer to the first character of the value, or NULL.
 */
static const char *find_key(const char *start, const char *key)
{
  char needle[128];
  snprintf(needle, sizeof needle, "\"%s\"", key);
  size_t nlen = strlen(needle);

  const char *p = start;
  while ((p = strstr(p, needle)) != NULL)
  {
    const char *q = skip_ws(p + nlen);
    if (*q == ':') return skip_ws(q + 1);
    p += nlen;   /* it was a value, not a key; keep looking */
  }
  return NULL;
}

/* Return a malloc'd copy of the string value of `key`, searching from `start`. */
static char *extract_string(const char *start, const char *key)
{
  const char *v = find_key(start, key);
  if (!v || *v != '"') return NULL;
  v++;
  const char *end = strchr(v, '"');
  if (!end) return NULL;
  return strndup(v, (size_t)(end - v));
}

/* Find the "url" belonging to the manifest entry with this exact id. */
static char *find_version_url(const char *manifest, const char *version)
{
  const char *p = manifest;
  for (;;)
  {
    const char *v = find_key(p, "id");
    if (!v) return NULL;
    if (*v == '"')
    {
      v++;
      size_t vlen = strlen(version);
      if (strncmp(v, version, vlen) == 0 && v[vlen] == '"') return extract_string(v, "url");
    }
    p = v;   /* advance past this id */
  }
}

static int save_file(const char *name, const unsigned char *data, size_t len)
{
  FILE *f = fopen(name, "wb");
  if (!f) { perror(name); return -1; }
  size_t w = fwrite(data, 1, len, f);
  fclose(f);
  return w == len ? 0 : -1;
}

int dwnld_server(const char *inst_name, const char *inst_root, const char *edition, const char *version)
{
  int rc = 1;
  size_t mlen = 0, vlen = 0, jlen = 0;
  unsigned char *manifest = NULL, *vjson = NULL, *jar = NULL;
  char *version_url = NULL, *server_url = NULL;

  if (strcmp(edition, "java") == 0 || strcmp(edition, "Java") == 0)
  {
    manifest = https_get(MANIFEST_URL, &mlen);
    if (!manifest) { fprintf(stderr, "failed to fetch manifest\n"); goto out; }

    version_url = find_version_url((char *)manifest, version);
    if (!version_url) { fprintf(stderr, "version '%s' not found in manifest\n", version); goto out; }
    printf("\nversion is %s url is %s\n", version, version_url);

    vjson = https_get(version_url, &vlen);
    if (!vjson) { fprintf(stderr, "failed to fetch version json\n"); goto out; }

    /* "server":{"sha1":"...","size":...,"url":"..."} inside "downloads".
       The closing quote in "server": keeps it from matching "server_mappings". */
    const char *server_obj = find_key((char *)vjson, "server");
    if (server_obj)
        server_url = extract_string(server_obj, "url");
    if (!server_url) { fprintf(stderr, "no server download for this version\n"); goto out; }
    printf("server jar url is %s\n", server_url);

    jar = https_get(server_url, &jlen);
    if (!jar) { fprintf(stderr, "failed to download jar\n"); goto out; }

    char outname[192];
    snprintf(outname, sizeof outname, "%s/server.jar", inst_root);
    if (save_file(outname, jar, jlen) != 0) goto out;
    printf("saved %s (%zu bytes)\n", outname, jlen);
    rc = 0;
  }

  else if (strcmp(edition, "bedrock") == 0 || strcmp(edition, "Bedrock") == 0)
  {
    TODO: // add bedrock support
  }

out:
  free(manifest);
  free(vjson);
  free(jar);
  free(version_url);
  free(server_url);
  return rc;
}