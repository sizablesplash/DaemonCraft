/*
 * Copyright (C) SizableSplash 2026
 */

#include "../daemoncraft.h"

static int split_url(const char *url, char **host, char **path)
{
  const char *prefix = "https://";
  size_t plen = strlen(prefix);
  
  if (strncmp(url, prefix, plen) != 0) return -1;

  const char *h = url + plen;
  const char *slash = strchr(h, '/');
  
  if (!slash)
  {
    *host = strdup(h);
    *path = strdup("/");
  } 
  
  else
  {
    *host = strndup(h, (size_t)(slash - h));
    *path = strdup(slash);
  }

  return (*host && *path) ? 0 : -1;
}

static unsigned char *https_get_once(const char *url, size_t *out_len, char *loc, size_t locsz)
{
  char *host = NULL, *path = NULL;
  SSL_CTX *ctx = NULL;
  BIO *bio = NULL;
  unsigned char *buf = NULL, *body = NULL;
  size_t len = 0, cap = 0;

  if (split_url(url, &host, &path) != 0)
  {
    printf("bad url: %s\n", url);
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
  SSL_set_tlsext_host_name(ssl, host);
  SSL_set1_host(ssl, host);

  char hostport[512];
  snprintf(hostport, sizeof hostport, "%s:443", host);
  BIO_set_conn_hostname(bio, hostport);

  if (BIO_do_connect(bio) <= 0) goto ssl_err;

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

  for (;;)
  {
    if (len + 4097 > cap)
    {
      cap = cap ? cap * 2 : 65536;
      unsigned char *tmp = realloc(buf, cap);

      if (!tmp)
      {
        perror("realloc");
        goto done;
      }
      
      buf = tmp;
    }

    int r = BIO_read(bio, buf + len, 4096);

    if (r <= 0) break;
    
    len += (size_t)r;
  }

  if (!buf || len == 0)
  {
    printf("empty response\n");
    goto done;
  }
  
  buf[len] = '\0';

  char *eol = strstr((char *)buf, "\r\n");
  int code = 0;

  if (eol) sscanf((char *)buf, "HTTP/%*s %d", &code);

  if (code >= 300 && code < 400 && loc)
  {
    char *l = strcasestr((char *)buf, "\r\nLocation:");

    if (l)
    {
      l += strlen("\r\nLocation:");

      while (*l == ' ') l++;

      size_t k = strcspn(l, "\r\n");

      if (k < locsz)
      {
        memcpy(loc, l, k);
        loc[k] = '\0';
      }
    }

    goto done;
  }

  if (!eol || !memmem(buf, (size_t)(eol - (char *)buf), " 200", 4))
  {
    printf
    (
      "HTTP error: %.*s\n",
      eol ? (int)(eol - (char *)buf) : 40, buf
    );

    goto done;
  }

  unsigned char *hdr_end = memmem(buf, len, "\r\n\r\n", 4);

  if (!hdr_end)
  {
    printf("malformed response\n");
    goto done;
  }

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

unsigned char *https_get(const char *url, size_t *out_len)
{
  char cur[2048], loc[2048];
  snprintf(cur, sizeof cur, "%s", url);

  for (int hop = 0; hop < 5; hop++)
  {
    loc[0] = '\0';
    unsigned char *r = https_get_once(cur, out_len, loc, sizeof loc);

    if (r || !loc[0]) return r;

    if (loc[0] == '/')
    {
      char *h = NULL, *p = NULL;

      if (split_url(cur, &h, &p) != 0)
      {
        free(h);
        free(p);
        return NULL;
      }

      snprintf(cur, sizeof cur, "https://%s%s", h, loc);
      free(h);
      free(p);
    }

    else snprintf(cur, sizeof cur, "%s", loc);
  }

  printf("too many redirects\n");
  return NULL;
}

static const char *skip_ws(const char *p)
{
  while (*p == ' ' || *p == '\t' || *p == '\r' || *p == '\n') p++;
  return p;
}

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
    
    p += nlen;
  }

  return NULL;
}

static char *extract_string(const char *start, const char *key)
{
  const char *v = find_key(start, key);

  if (!v || *v != '"') return NULL;
  
  v++;
  const char *end = strchr(v, '"');
  
  if (!end) return NULL;
  
  return strndup(v, (size_t)(end - v));
}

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
    
    p = v;
  }
}

static int save_file(const char *name, const unsigned char *data, size_t len)
{
  FILE *f = fopen(name, "wb");

  if (!f)
  {
    perror(name);
    return -1;
  }

  size_t w = fwrite(data, 1, len, f);
  fclose(f);
  return w == len ? 0 : -1;
}

char *extract_bedrock_version_from_url(const char *url)
{
  const char *prefix = "bedrock-server-";
  const char *start = url ? strstr(url, prefix) : NULL;

  if (!start) return NULL;

  start += strlen(prefix);

  const char *end = strstr(start, ".zip");

  if (!end || end <= start) return NULL;

  return strndup(start, (size_t)(end - start));
}

char *find_bedrock_url(const char *json, const char *type, char *bds_vers, size_t vers_cap)
{
  const char *p = json;

  for (;;)
  {
    const char *v = find_key(p, "downloadType");

    if (!v) return NULL;

    if (*v == '"')
    {
      size_t tl = strlen(type);

      if (strncmp(v + 1, type, tl) == 0 && v[1 + tl] == '"')
      {
        const char *open = v;

        while (open > json && *open != '{') open--;

        const char *close = strchr(v, '}');

        if (!close) return NULL;

        char *obj = strndup(open, (size_t)(close - open + 1));
        char *url = extract_string(obj, "downloadUrl");
        free(obj);

        if (url && bds_vers && vers_cap > 0)
        {
          char *ver = extract_bedrock_version_from_url(url);
          if (ver)
          {
            snprintf(bds_vers, vers_cap, "%s", ver);
            free(ver);
          }
          else
          {
            bds_vers[0] = '\0';
          }
        }

        return url;
      }
    }

    p = v;
  }
}

static void ensure_parent_dirs(const char *full_path, const char *dest_dir)
{
  size_t base_len = strlen(dest_dir);
  char tmp[1024];

  snprintf(tmp, sizeof tmp, "%s", full_path);

  for (char *p = tmp + base_len; *p; p++)
  {
    if (*p == '/')
    {
      *p = '\0';

      if (tmp[0] != '\0')
      {
        mkdir(tmp, 0775);
      }
      *p = '/';
    }
  }
}

int extract_zip(const char *zip_path, const char *dest_dir)
{
  int err = 0;
  zip_t *za = zip_open(zip_path, 0, &err);

  if (!za)
  {
    zip_error_t ziperror;
    zip_error_init_with_code(&ziperror, err);
    printf("Failed to open zip '%s': %s\n", zip_path, zip_error_strerror(&ziperror));
    zip_error_fini(&ziperror);
    return -1;
  }

  zip_int64_t num_entries = zip_get_num_entries(za, 0);

  for (zip_int64_t i = 0; i < num_entries; i++)
  {
    struct zip_stat sb;

    if (zip_stat_index(za, i, 0, &sb) != 0) continue;

    if (strstr(sb.name, "..") != NULL)
    {
      printf("Skipping unsafe path: %s\n", sb.name);
      continue;
    }

    char full_path[1024];
    snprintf(full_path, sizeof(full_path), "%s/%s", dest_dir, sb.name);

    size_t name_len = strlen(sb.name);
    
    if (name_len > 0 && sb.name[name_len - 1] == '/')
    {
      mkdir(full_path, 0775);
      continue;
    }

    ensure_parent_dirs(full_path, dest_dir);

    zip_file_t *zf = zip_fopen_index(za, i, 0);

    if (!zf)
    {
      printf("Failed to open entry %s\n", sb.name);
      continue;
    }

    FILE *out = fopen(full_path, "wb");
    if (!out)
    {
      perror("fopen");
      zip_fclose(zf);
      continue;
    }

    char buf[8192];
    zip_int64_t bytes_read;

    while ((bytes_read = zip_fread(zf, buf, sizeof(buf))) > 0) fwrite(buf, 1, bytes_read, out);

    fclose(out);
    zip_fclose(zf);
  }

  zip_close(za);
  return 0;
}

static int valid_ver(const char *v)
{
  if (!v || !*v) return 0;

  for (; *v; v++)
  {
    if (!isalnum((unsigned char)*v) && *v != '.' && *v != '-' && *v != '_')
    {
      return 0;
    }
  }

  return 1;
}

static int run_cmd(const char *dir, char *const argv[])
{
  pid_t pid = fork();

  if (pid < 0)
  {
    perror("fork");
    return -1;
  }

  if (pid == 0)
  {
    if (chdir(dir) != 0)
    {
      perror("chdir");
      _exit(126);
    }

    execvp(argv[0], argv);
    perror(argv[0]);
    _exit(127);
  }

  int st;

  if (waitpid(pid, &st, 0) < 0)
  {
    perror("waitpid");
    return -1;
  }

  return (WIFEXITED(st) && WEXITSTATUS(st) == 0) ? 0 : -1;
}

static int fetch_to(const char *url, const char *path)
{
  size_t len = 0;
  unsigned char *data = https_get(url, &len);

  if (!data) return -1;

  int rc = save_file(path, data, len);
  free(data);
  return rc;
}

static char *xml_tag(const char *xml, const char *tag)
{
  char open[64], close[64];
  snprintf(open, sizeof open, "<%s>", tag);
  snprintf(close, sizeof close, "</%s>", tag);

  const char *s = strstr(xml, open);

  if (!s) return NULL;

  s += strlen(open);
  const char *e = strstr(s, close);

  if (!e) return NULL;

  return strndup(s, (size_t)(e - s));
}

static char *xml_last_version(const char *xml, const char *prefix)
{
  char *best = NULL;
  size_t plen = strlen(prefix);
  const char *p = xml;

  while ((p = strstr(p, "<version>")) != NULL)
  {
    p += strlen("<version>");

    if (strncmp(p, prefix, plen) == 0)
    {
      const char *e = strstr(p, "</version>");

      if (!e) break;

      free(best);
      best = strndup(p, (size_t)(e - p));
    }
  }

  return best;
}

static char *first_stable_version(const char *json)
{
  const char *p = json;

  while ((p = strchr(p, '{')) != NULL)
  {
    const char *end = strchr(p, '}');

    if (!end) return NULL;

    char *obj = strndup(p, (size_t)(end - p + 1));
    const char *st = find_key(obj, "stable");
    char *ver = (st && strncmp(st, "true", 4) == 0) ? extract_string(obj, "version") : NULL;
    free(obj);

    if (ver) return ver;

    p = end + 1;
  }

  return NULL;
}

static int get_installer(const char *root, const char *url, char *path, size_t pathsz)
{
  snprintf(path, pathsz, "%s/installer.jar", root);
  printf("downloading installer: %s\n", url);
  return fetch_to(url, path);
}

static int install_fabric(const char *root, const char *mc)
{
  int rc = -1;
  char *loader = NULL, *installer = NULL;
  unsigned char *lj = NULL, *ij = NULL;
  size_t n = 0;

  lj = https_get(FABRIC_META "/versions/loader", &n);
  ij = https_get(FABRIC_META "/versions/installer", &n);

  if (!lj || !ij)
  {
    printf("failed to fetch Fabric version lists\n");
    goto out;
  }

  loader = first_stable_version((char *)lj);
  installer = first_stable_version((char *)ij);

  if (!loader || !installer)
  {
    printf("no stable Fabric loader/installer found\n");
    goto out;
  }

  char url[512], path[1024];
  snprintf(url, sizeof url, FABRIC_META "/versions/loader/%s/%s/%s/server/jar", mc, loader, installer);
  snprintf(path, sizeof path, "%s/fabric-server-launch.jar", root);

  printf("fabric loader %s, installer %s\n", loader, installer);

  if (fetch_to(url, path) != 0)
  {
    printf("Fabric download failed (does %s exist for Fabric?)\n", mc);
    goto out;
  }

  printf("saved %s\n", path);
  rc = 0;

out:
  free(lj);
  free(ij);
  free(loader);
  free(installer);
  return rc;
}

static int install_paper(const char *root, const char *mc)
{
  int rc = -1;
  char url[512], path[1024];
  char *jar_url = NULL;
  unsigned char *body = NULL;
  size_t n = 0;

  snprintf(url, sizeof url, PAPER_FILL "/%s/builds/latest", mc);
  body = https_get(url, &n);

  if (!body)
  {
    printf("failed to query Paper for %s\n", mc);
    goto out;
  }

  const char *ch = find_key((char *)body, "channel");

  if (!ch || strncmp(ch, "\"STABLE\"", 8) != 0) printf("warning: latest Paper build for %s is not on the STABLE channel\n", mc);

  const char *dl = find_key((char *)body, "server:default");

  if (dl) jar_url = extract_string(dl, "url");

  if (!jar_url)
  {
    printf("no server download in Paper response\n");
    goto out;
  }

  snprintf(path, sizeof path, "%s/server.jar", root);
  printf("paper url is %s\n", jar_url);

  if (fetch_to(jar_url, path) != 0) goto out;

  printf("saved %s\n", path);
  rc = 0;

out:
  free(body);
  free(jar_url);
  return rc;
}

static int install_forge(const char *root, const char *mc)
{
  int rc = -1;
  char key[128], url[512], path[1024];
  char *forge = NULL;
  unsigned char *promos = NULL;
  size_t n = 0;

  promos = https_get(FORGE_PROMOS, &n);

  if (!promos)
  {
    printf("failed to fetch Forge promotions\n");
    goto out;
  }

  snprintf(key, sizeof key, "%s-recommended", mc);
  forge = extract_string((char *)promos, key);

  if (!forge)
  {
    snprintf(key, sizeof key, "%s-latest", mc);
    forge = extract_string((char *)promos, key);
  }

  if (!forge)
  {
    printf("no Forge build listed for Minecraft %s\n", mc);
    goto out;
  }

  printf("forge build %s-%s\n", mc, forge);

  snprintf(url, sizeof url, FORGE_MAVEN "/%s-%s/forge-%s-%s-installer.jar", mc, forge, mc, forge);

  if (get_installer(root, url, path, sizeof path) != 0) goto out;

  char *argv[] = { "java", "-jar", "installer.jar", "--installServer", NULL };

  if (run_cmd(root, argv) != 0)
  {
    printf("Forge installer failed\n");
    goto out;
  }

  char libs[1024];
  snprintf(libs, sizeof libs, "%s/libraries", root);

  if (access(libs, F_OK) != 0)
  {
    printf("Forge installer produced no libraries folder\n");
    goto out;
  }

  unlink(path);
  rc = 0;

out:
  free(promos);
  free(forge);
  return rc;
}

static int install_neoforge(const char *root, const char *mc)
{
  printf("Not supported yet due to bugs\n");
  return -1;

  int rc = -1;
  char prefix[64], url[512], path[1024];
  char *neo = NULL;
  unsigned char *meta = NULL;
  size_t n = 0;

  const char *s = (strncmp(mc, "1.", 2) == 0) ? mc + 2 : mc;

  if (strchr(s, '.')) snprintf(prefix, sizeof prefix, "%s.", s);

  else snprintf(prefix, sizeof prefix, "%s.0.", s);

  meta = https_get(NEO_META, &n);

  if (!meta)
  {
    printf("failed to fetch NeoForge metadata\n");
    goto out;
  }

  neo = xml_last_version((char *)meta, prefix);

  if (!neo)
  {
    printf("no NeoForge build found for Minecraft %s (prefix %s)\n", mc, prefix);
    goto out;
  }

  printf("neoforge build %s\n", neo);

  snprintf(url, sizeof url, NEO_MAVEN "/%s/neoforge-%s-installer.jar", neo, neo);

  if (get_installer(root, url, path, sizeof path) != 0) goto out;

  char *argv[] = { "java", "-jar", "installer.jar", "--installServer", NULL };

  if (run_cmd(root, argv) != 0)
  {
    printf("NeoForge installer failed\n");
    goto out;
  }

  char libs[1024];
  snprintf(libs, sizeof libs, "%s/libraries", root);

  if (access(libs, F_OK) != 0)
  {
    printf("NeoForge installer produced no libraries folder\n");
    goto out;
  }

  unlink(path);
  rc = 0;

out:
  free(meta);
  free(neo);
  return rc;



  TODO: // fix
}

static int install_quilt(const char *root, const char *mc)
{
  printf("Not supported yet due to bugs\n");
  return -1;

  int rc = -1;
  char url[512], path[1024];
  char *inst = NULL;
  unsigned char *meta = NULL;
  size_t n = 0;

  meta = https_get(QUILT_META, &n);

  if (!meta)
  {
    printf( "failed to fetch Quilt metadata\n");
    goto out;
  }

  inst = xml_tag((char *)meta, "release");

  if (!inst)
  {
    printf("no Quilt installer release found\n");
    goto out;
  }

  printf("quilt installer %s\n", inst);

  snprintf(url, sizeof url, QUILT_MAVEN "/%s/quilt-installer-%s.jar", inst, inst);

  if (get_installer(root, url, path, sizeof path) != 0) goto out;

  char *argv[] =
  {
    "java", "-jar", "installer.jar", "install", "server", (char *)mc,
    "--download-server", "--install-dir=.", NULL
  };

  if (run_cmd(root, argv) != 0)
  {
    printf("Quilt installer failed\n");
    goto out;
  }

  char launch[1024];
  snprintf(launch, sizeof launch, "%s/quilt-server-launch.jar", root);

  if (access(launch, F_OK) != 0)
  {
    printf("Quilt installer produced no launch jar (is %s supported by Quilt yet?)\n", mc);
    goto out;
  }

  unlink(path);
  rc = 0;

out:
  free(meta);
  free(inst);
  return rc;


  TODO: // fix
}

static int install_spigot(const char *root, const char *mc)
{
  printf("Not supported yet due to bugs\n");
  return -1;

  char path[1024];
  char *git[] ={ "git", "--version", NULL };

  if (run_cmd(root, git) != 0)
  {
    printf( "Spigot needs git installed (BuildTools uses it)\n");
    return -1;
  }

  snprintf(path, sizeof path, "%s/BuildTools.jar", root);
  printf("downloading BuildTools: %s\n", SPIGOT_BT_URL);

  if (fetch_to(SPIGOT_BT_URL, path) != 0) return -1;

  printf("building Spigot %s with BuildTools; this can take several minutes...\n", mc);

  char *argv[] = { "java", "-jar", "BuildTools.jar", "--rev", (char *)mc, NULL };

  if (run_cmd(root, argv) != 0)
  {
    printf("BuildTools failed\n");
    return -1;
  }

  return 0;


  TODO: // fix
}

int install_modloader(const char *root, const char *mod, const char *mc)
{
  if (!valid_ver(mc))
  {
    printf( "invalid Minecraft version '%s'\n", mc ? mc : "");
    return -1;
  }

  if (strcasecmp(mod, "fabric") == 0) return install_fabric(root, mc);

  else if (strcasecmp(mod, "paper") == 0) return install_paper(root, mc);

  else if (strcasecmp(mod, "forge") == 0) return install_forge(root, mc);

  else if (strcasecmp(mod, "neoforge") == 0) return install_neoforge(root, mc);

  else if (strcasecmp(mod, "quilt") == 0) return install_quilt(root, mc);

  else if (strcasecmp(mod, "spigot") == 0) return install_spigot(root, mc);

  else
  {
    printf("Unknown mod loader: '%s'\n", mod);
    return -1;
  }
}

int update_inst(const char *inst_name, const char *inst_path)
{
  char check_vers[128];
  inst_conf cfg = {0};

  inst_conf_file(inst_name, inst_path, &cfg);

  if (strcmp(cfg.edit, "java") == 0 || strcmp(cfg.edit, "Java") == 0)
  {
    printf("Nothing currently setup for Java\n");
    return 0;
  }

  else if (strcmp(cfg.edit, "bedrock") == 0 || strcmp(cfg.edit, "Bedrock") == 0)
  {
    bds_vers_check(check_vers, sizeof(check_vers), &cfg);

    if (check_vers[0] == '\0')
    {
      printf("Failed to check latest version\n");
      return -1;
    }

    if (strcmp(cfg.bds_vers, check_vers) < 0)
    {
      printf
      (
        "WARNING: Server needs to be updated\n\n"

        "Current server version: '%s'\n"
        "Latest BDS version: '%s'\n",
        cfg.ver, check_vers
      );

      return 0;
    }

    else if (strcmp(cfg.bds_vers, check_vers) > 0)
    {
      printf
      (
        "WARNING: Current BDS version is newer than latest BDS version:\n\n"

        "Current BDS version: '%s'\n"
        "Latest BDS version: '%s'\n",
        cfg.bds_vers, check_vers
      );

      return 0;
    }

    else if (strcmp(cfg.bds_vers, check_vers) == 0)
    {
      printf("Current version is latest version. No need to update.\n");
      return 0;
    }

    printf("Not setup yet\n");
    
    TODO: // addd the update feature
  }

  else
  {
    printf("Unknown edition: '%s'\n", cfg.edit);
    return -1;
  }

  return 0;
}

int dwnld_server(const char *inst_name, const char *inst_root, const char *edition, const char *version, const char *mod, char *bds_vers, size_t buf)
{
  int rc = 1;
  size_t mlen = 0, vlen = 0, jlen = 0;
  unsigned char *manifest = NULL, *vjson = NULL, *jar = NULL;
  char *version_url = NULL, *server_url = NULL;

  char json_url[4096];

  if (strcmp(edition, "java") == 0 || strcmp(edition, "Java") == 0)
  {
    if (mod[0] != '\0' && strcasecmp(mod, "vanilla") != 0)
    {
      printf("Mod loader: '%s'\n", mod);
      return install_modloader(inst_root, mod, version) == 0 ? 0 : -1;
    }

    else if (strcmp(mod, "vanilla") == 0 || strcmp(mod, "Vanilla") == 0 || mod[0] == '\0')
    {
      snprintf(json_url, sizeof(json_url), "%s", JAVA_URL);
    }

    else
    {
      printf("Some error happened, assuming to be vanilla\n");
      snprintf(json_url, sizeof(json_url), "%s", JAVA_URL);
    }

    manifest = https_get(json_url, &mlen);
    
    if (!manifest)
    {
      printf("failed to fetch manifest\n");
      goto out;
    }

    version_url = find_version_url((char *)manifest, version);
    
    if (!version_url)
    {
      printf("version '%s' not found in manifest\n", version);
      goto out;
    }

    printf("\nversion is %s url is %s\n", version, version_url);

    vjson = https_get(version_url, &vlen);

    if (!vjson)
    {
      printf("failed to fetch version json\n");
      goto out;
    }

    const char *server_obj = find_key((char *)vjson, "server");

    if (server_obj) server_url = extract_string(server_obj, "url");
    
    if (!server_url)
    {
      printf("no server download for this version\n");
      goto out;
    }
    
    printf("server jar url is %s\n", server_url);

    jar = https_get(server_url, &jlen);

    if (!jar)
    {
      printf("failed to download jar\n");
      goto out;
    }

    char outname[192];
    snprintf(outname, sizeof outname, "%s/server.jar", inst_root);

    if (save_file(outname, jar, jlen) != 0)goto out;

    printf("saved %s (%zu bytes)\n", outname, jlen);
    rc = 0;
  }

  else if (strcmp(edition, "bedrock") == 0 || strcmp(edition, "Bedrock") == 0)
  {
    const char *type =
    (
      strcmp(version, "preview") == 0
    )? "serverBedrockPreviewLinux": "serverBedrockLinux";

    size_t llen = 0;
    unsigned char *links = https_get(BDS_URL, &llen);

    if (!links)
    {
      printf("failed to fetch bedrock download list\n");
      goto out;
    }

    server_url = find_bedrock_url((char *)links, type, bds_vers, buf);
    free(links);

    if (!server_url)
    {
      printf("no download of type '%s' found\n", type);
      goto out;
    }

    printf("bedrock zip url is %s\n", server_url);

    jar = https_get(server_url, &jlen);

    if (!jar)
    {
      printf("failed to download bedrock zip\n");
      goto out;
    }

    char outname[192];
    snprintf(outname, sizeof outname, "%s/bedrock-server.zip", inst_root);

    if (save_file(outname, jar, jlen) != 0) goto out;

    printf("saved %s (%zu bytes)\n", outname, jlen);
    rc = 0;


    if (extract_zip(outname, inst_root) != 0)
    {
      printf("Failed to extract BDS zip\n");
      return -1;
    }

    else printf("Sucessfully extrated BDS\n");

    if (remove(outname) != 0) printf("Failed to delete zip file\n");

    char bds[1024];
    snprintf(bds, sizeof(bds), "%s/bedrock_server", inst_root);

    if (chmod(bds, 0775) != 0)
    {
      printf("Failed to make server executable. Run 'chmod +x %s' to do so\n", bds);
      return -1;
    }

    return 0;
  }

  else if (edition[0] == '\0')
  {
    printf("Edition not specified\n");
    return -1;
  }

  else
  {
    printf("ERROR. Edition: '%s' not valid. Must be Java or Bedrock\n", edition);
    return -1;
  }

out:
  free(manifest);
  free(vjson);
  free(jar);
  free(version_url);
  free(server_url);
  return rc;
}