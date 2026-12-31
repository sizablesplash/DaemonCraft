/*
 * Copyright (C) SizableSplash 2026
 */

#include "../daemoncraft.h"

#define FILE_VERS "3.0"

/*
 * Copyright (C) SizableSplash 2026
 *
 * Config reader adapted from nginx's ngx_conf_file.c
 * Copyright (C) Igor Sysoev
 * Copyright (C) Nginx, Inc.
 * See LICENSE.nginx for license info.
 */

enum { DC_ERROR = -1, DC_OK, DC_BLOCK_START, DC_BLOCK_DONE, DC_FILE_DONE };

static const char dc_logged[] = "";

static void dc_error(const dc_conf_t *cf, const char *msg, const char *arg)
{
  wrte_log("Config error: ");
  wrte_log(msg, arg);
  wrte_log(" in %s:%u\n", cf->file, cf->line);
}

static int is_space(char c)
{
  return c == ' ' || c == '\t' || c == '\r' || c == '\n';
}

static int dc_read_word(dc_conf_t *cf, char *out)
{
  char   quote = 0, ch;
  size_t len = 0;

  if (*cf->pos == '"' || *cf->pos == '\'') quote = *cf->pos++;

  while (cf->pos < cf->end)
  {
    ch = *cf->pos;

    if (quote)
    {
      if (ch == quote)
      {
        cf->pos++;

        if (cf->pos < cf->end && !is_space(*cf->pos) && *cf->pos != ';' && *cf->pos != '{')
        {
          dc_error(cf, "%s", "unexpected character after closing quote");
          return DC_ERROR;
        }

        out[len] = '\0';
        return DC_OK;
      }
    }

    else if (is_space(ch) || ch == ';' || ch == '{')
    {
      out[len] = '\0';
      return DC_OK;
    }

    cf->pos++;

    if (ch == '\\' && cf->pos < cf->end)
    {
      char next = *cf->pos++;

      switch (next)
      {
        case '"': case '\'': case '\\': ch = next; break;
        case 't': ch = '\t'; break;
        case 'r': ch = '\r'; break;
        case 'n': ch = '\n'; break;
        default:  cf->pos--;
      }
    }

    if (ch == '\n') cf->line++;

    if (len >= DC_MAX_WORD - 1)
    {
      dc_error(cf, "%s", "too long parameter");
      return DC_ERROR;
    }

    out[len++] = ch;
  }

  dc_error(cf, "%s", "unexpected end of file, expecting \";\" or \"}\"");
  return DC_ERROR;
}

static int dc_read_token(dc_conf_t *cf)
{
  char ch;

  cf->nargs = 0;

  while (cf->pos < cf->end)
  {
    ch = *cf->pos;

    if (ch == '\n') cf->line++;

    if (is_space(ch))
    {
      cf->pos++;
      continue;
    }

    if (ch == '#')
    {
      while (cf->pos < cf->end && *cf->pos != '\n') cf->pos++;
      continue;
    }

    if (ch == ';' || ch == '{')
    {
      cf->pos++;

      if (cf->nargs == 0)
      {
        dc_error(cf, "unexpected \"%s\"", ch == ';' ? ";" : "{");
        return DC_ERROR;
      }

      return ch == ';' ? DC_OK : DC_BLOCK_START;
    }

    if (ch == '}')
    {
      cf->pos++;

      if (cf->nargs != 0)
      {
        dc_error(cf, "%s", "unexpected \"}\"");
        return DC_ERROR;
      }

      return DC_BLOCK_DONE;
    }

    if (cf->nargs == DC_MAX_ARGS)
    {
      dc_error(cf, "too many arguments, is \";\" missing after \"%s\"?", cf->args[0]);
      return DC_ERROR;
    }

    if (dc_read_word(cf, cf->args[cf->nargs]) != DC_OK) return DC_ERROR;

    cf->nargs++;
  }

  if (cf->nargs > 0)
  {
    dc_error(cf, "%s", "unexpected end of file, expecting \";\" or \"}\"");
    return DC_ERROR;
  }

  return DC_FILE_DONE;
}

static int dc_handle(dc_conf_t *cf, int last, void *conf)
{
  const dc_command_t *cmd;
  const char *name = cf->args[0];
  const char *rv;
  int found = 0;

  for (cmd = cf->commands; cmd->name; cmd++)
  {
    if (strcmp(name, cmd->name) != 0) continue;

    found = 1;

    if (!(cmd->type & cf->context)) continue;

    if (!(cmd->type & DC_BLOCK) && last != DC_OK)
    {
      dc_error(cf, "directive \"%s\" is not terminated by \";\"", name);
      return -1;
    }

    if ((cmd->type & DC_BLOCK) && last != DC_BLOCK_START)
    {
      dc_error(cf, "directive \"%s\" has no opening \"{\"", name);
      return -1;
    }

    if ((cmd->type & DC_1MORE) ? cf->nargs < 2 : !(cmd->type & (1u << (cf->nargs - 1))))
    {
      dc_error(cf, "invalid number of arguments in \"%s\" directive", name);
      return -1;
    }

    rv = cmd->set(cf, cmd, conf);

    if (rv == NULL) return 0;

    if (rv != dc_logged)
    {
      printf("Config error: \"%s\" directive %s in %s:%u\n", name, rv, cf->file, cf->line);
    }

    return -1;
  }

  dc_error(cf, found ? "\"%s\" directive is not allowed here" : "unknown directive \"%s\"", name);
  return -1;
}

static int dc_parse(dc_conf_t *cf, int in_block, void *conf)
{
  for ( ;; )
  {
    int rc = dc_read_token(cf);

    if (rc == DC_ERROR) return -1;

    if (rc == DC_BLOCK_DONE)
    {
      if (in_block) return 0;

      dc_error(cf, "%s", "unexpected \"}\"");
      return -1;
    }

    if (rc == DC_FILE_DONE)
    {
      if (!in_block) return 0;

      dc_error(cf, "%s", "unexpected end of file, expecting \"}\"");
      return -1;
    }

    if (dc_handle(cf, rc, conf) != 0) return -1;
  }
}

const char *dc_set_str_slot(dc_conf_t *cf, const dc_command_t *cmd, void *conf)
{
  char *field = (char *) conf + cmd->offset;

  if (field[0] != '\0') return "is duplicate";

  if (cf->args[1][0] == '\0') return "has an empty value";

  if (strlen(cf->args[1]) >= cmd->size) return "value is too long";

  strcpy(field, cf->args[1]);

  return NULL;
}

const char *dc_set_path_slot(dc_conf_t *cf, const dc_command_t *cmd, void *conf)
{
  size_t len = strlen(cf->args[1]);

  if (len > 1 && cf->args[1][len - 1] == '/') cf->args[1][len - 1] = '\0';

  return dc_set_str_slot(cf, cmd, conf);
}

const char *dc_set_block(dc_conf_t *cf, const dc_command_t *cmd, void *conf)
{
  unsigned int prev = cf->context;
  int rc;

  cf->context = cmd->child;
  rc = dc_parse(cf, 1, conf);
  cf->context = prev;

  return rc == 0 ? NULL : dc_logged;
}

int dc_conf_parse_file(const char *path, const dc_command_t *commands, void *conf)
{
  dc_conf_t cf;
  char *data = NULL;
  long size;
  int rc = -1;
  FILE *fp = fopen(path, "rb");

  if (!fp)
  {
    wrte_log("Failed to open config file '%s': %s\n", path, strerror(errno));
    return -1;
  }

  if (fseek(fp, 0, SEEK_END) != 0 || (size = ftell(fp)) < 0 || fseek(fp, 0, SEEK_SET) != 0)
  {
    wrte_log("Failed to read config file '%s'\n", path);
    goto done;
  }

  data = malloc((size_t) size + 1);

  if (!data || fread(data, 1, (size_t) size, fp) != (size_t) size)
  {
    wrte_log("Failed to read config file '%s'\n", path);
    goto done;
  }

  cf.file = path;
  cf.line = 1;
  cf.pos = data;
  cf.end = data + size;
  cf.commands = commands;
  cf.context = DC_ROOT;

  rc = dc_parse(&cf, 0, conf);

done:

  free(data);
  fclose(fp);

  return rc;
}


static const dc_command_t inst_commands[] =
{
  DC_SECTION("server", DC_ROOT, DC_SERVER),

  DC_SECTION("daemondeck", DC_SERVER, DC_DMNDCK),
 
  DC_STR("listen", DC_DMNDCK, inst_conf, listen_adr),
  DC_STR("web_server", DC_DMNDCK, inst_conf, web_server),
  DC_STR("fpm_sock", DC_DMNDCK, inst_conf, fpm_sock),

  DC_STR("name", DC_SERVER, inst_conf, name),
  DC_STR("edition", DC_SERVER, inst_conf, edit),
  DC_STR("version", DC_SERVER, inst_conf, ver),
  DC_STR("bds_vers", DC_SERVER, inst_conf, bds_vers),

  DC_SECTION("mod", DC_SERVER, DC_MOD),

  DC_STR("mod_loader", DC_MOD, inst_conf, mod),
  DC_STR("loader_version", DC_MOD, inst_conf, mod_vers),
  DC_STR("loader_installer", DC_MOD, inst_conf, mod_installer),

  DC_SECTION("startup", DC_SERVER, DC_STARTUP),

  DC_STR("exec", DC_STARTUP, inst_conf, exec),
  DC_STR("min_ram", DC_STARTUP, inst_conf, min),
  DC_STR("max_ram", DC_STARTUP, inst_conf, max),
  DC_STR("jdk_vers", DC_STARTUP, inst_conf, jva_vrs),
  DC_STR("cli", DC_STARTUP, inst_conf, nogui),
  DC_STR("on_boot", DC_STARTUP, inst_conf, on_boot),

  DC_NULL_COMMAND
};

int read_conf(const char *inst_name, const char *inst_conf_path, inst_conf *cfg)
{
  if (dc_conf_parse_file(inst_conf_path, inst_commands, cfg) != 0) return -1;

  if (cfg->edit[0] == '\0' || cfg->ver[0] == '\0')
  {
    wrte_log("'%s' must set both 'edition' and 'version' inside server { }\n", inst_conf_path);
    return -1;
  }

  int bedrock = strcmp(cfg->edit, "bedrock") == 0 || strcmp(cfg->edit, "Bedrock") == 0;

  if (cfg->name[0] == '\0') snprintf(cfg->name, sizeof(cfg->name), "%s", inst_name);
  if (cfg->mod[0] == '\0') snprintf(cfg->mod, sizeof(cfg->mod), "vanilla");
  if (cfg->nogui[0] == '\0') snprintf(cfg->nogui, sizeof(cfg->nogui), "nogui");

  if (cfg->exec[0] == '\0')
  {
    snprintf(cfg->exec, sizeof(cfg->exec), "%s", bedrock ? "./bedrock_server" : "server.jar");
  }

  return 0;
}

int token_reader(FILE *fp, char *buf, size_t max_len)
{
  int c;
  size_t len = 0;

  while ((c = fgetc(fp)) != EOF)
  {
    if (c == '#')
    {
      while ((c = fgetc(fp)) != EOF && c != '\n');
      continue;
    }

    if (!isspace(c))
    {
      ungetc(c, fp);
      break;
    }
  }

  if (c == EOF) return 0;

  c = fgetc(fp);

  if (c == '{' || c == '}' || c == ';')
  {
    buf[0] = (char)c;
    buf[1] = '\0';
    return 1;
  }

  if (c == '"')
  {
    while ((c = fgetc(fp)) != EOF)
    {
      if (c == '"') break;

      if (len < max_len)
      {
        buf[len++] = (char)c;
      }
    }

    buf[len] = '\0';
    return len > 0 ? 1 : 0;
  }

  ungetc(c, fp);
  while ((c = fgetc(fp)) != EOF)
  {
    if (isspace(c) || c == '{' || c == '}' || c == ';')
    {
      ungetc(c, fp);
      break;
    }

    if (len < max_len - 1)
    {
      buf[len++] = (char)c;
    }
  }

  buf[len] = '\0';
  return len > 0 ? 1 : 0;
}

int pid_file(const char *inst_path, const char *inst_name, FILE *fp, char *pid_char, size_t buf)
{
  if (!fp)
  {
//    printf("PID file does not exist. Instance may not be running.\n");
    return -1;
  }

  char token[512];

  while(token_reader(fp, token, sizeof(token)))
  {
    if (strcmp(token, "pid") == 0)
    {
      if (token_reader(fp, token, sizeof(token)))
      {
        snprintf(pid_char, buf, "%s", token);
      }

      break;
    }

    else
    {
//      printf("PID not found\n");
      fclose(fp);
      return -1;
    }
  }

  fclose(fp);

  return 0;
}

void list_conf(inst_conf *cfg)
{
  if (strcmp(cfg->edit, "java") == 0 || strcmp(cfg->edit, "Java") == 0)
  {
    if (strcmp(cfg->mod, "vanilla") == 0 || strcmp(cfg->mod, "Vanilla") == 0)
    {
      wrte_log("Config read:\n\n"

        "  Edition: '%s'\n"
        "  Version: '%s'\n"
        "  Min memory heap: '%s'\n"
        "  Max memory heap: '%s'\n"

        "  exec: '%s'\n"
        "  JDK version: '%s'\n"
        
        "\n",
        cfg->edit, cfg->ver, cfg->min, cfg->max,
        cfg->exec, cfg->jva_vrs
      );
    }

    else
    {
      wrte_log("Config read:\n\n"

        "  Edition: '%s'\n"
        "  Version: '%s'\n"
        "  Min memory heap: '%s'\n"
        "  Max memory heap: '%s'\n"

        "  Mod loader: '%s'\n"

        "  exec: '%s'\n"
        "  JDK version: '%s'\n"
        "  \n"
        
        "\n",
        cfg->edit, cfg->ver, cfg->min, cfg->max, cfg->mod,
        cfg->exec, cfg->jva_vrs
      );
    }
  }

  else if (strcmp(cfg->edit, "bedrock") == 0 || strcmp(cfg->edit, "Bedrock") == 0)
  {
    wrte_log("Config read:\n\n"

      "  Edition: '%s'\n"
      "  Version: '%s'\n"
      "  BDS version: '%s'\n"
      "  Startup: '%s'\n"
      "\n",
      cfg->edit, cfg->ver, cfg->bds_vers, cfg->exec
    );
  }

  else
  {
    wrte_log("Unkown edition: '%s'\n", cfg->edit);
  }
}

void bds_vers_check(char *check_vers, size_t buf, inst_conf *cfg)
{
  const char *type =
  (
    strcmp(cfg->ver, "preview") == 0
  )? "serverBedrockPreviewLinux": "serverBedrockLinux";

  size_t llen = 0;
  unsigned char *links = https_get(BDS_URL, &llen);

  if (links)
  {
    char *server_url = find_bedrock_url((char *)links, type, check_vers, buf);
    
    if (server_url)
    {
      /*
      printf
      (
        "Config shows: '%s %s'\n"
        "URL shows: '%s'\n",
        cfg->ver, cfg->bds_vers,
        check_vers
      );
      

      wrte_log("\n");
      */
    }
  }
}

int test_conf(const char *inst_name, const char *inst_path, inst_conf *cfg)
{
  struct stat st;
  int status = 0;

  if (strcmp(cfg->edit, "java") == 0 || strcmp(cfg->edit, "Java") == 0)
  {
    if (cfg->min[0] == '\0')
    {
      wrte_log("No valid minimum ram allocation config found\n");
      status = -1;
    }

    if (cfg->max[0] == '\0')
    {
      wrte_log("No maximum ram allocation found\n");
      status = -1;
    }

    char *check1, *check2;

    if (cfg->min[0] != '\0' && strncmp(cfg->min, "-Xms", 4) != 0)
    {
      wrte_log
      (
        "Needed parameters: '-Xms'\n"
        "Currently: '%s'\n",
        cfg->min
      );

      status = -1;
    }

    if (cfg->max[0] != '\0' && strncmp(cfg->max, "-Xmx", 4) != 0)
    {
      wrte_log
      (
        "Needed parameters: '-Xmx'\n"
        "Currently: '%s'\n",
        cfg->max
      );

      status = -1;
    }

    if (cfg->min[0] != '\0' && strncmp(cfg->min, "-Xms", 4) == 0) check1 = cfg->min + 4;
    else check1 = cfg->min;

    if (cfg->max[0] != '\0' && strncmp(cfg->max, "-Xmx", 4) == 0) check2 = cfg->max + 4;
    else check2 = cfg->max;

    int min = '\0';
    int max = '\0';

    if (cfg->min[0] != '\0') min = atoi(check1);
    if (cfg->max[0] != '\0') max = atoi(check2);

    if (cfg->min[0] != '\0' && min > max)
    {
      wrte_log
      (
        "Maximum memory heap cannot be smaller than the minimum\n"
        "Minimum: '%d'\n"
        "Maximum: '%d'\n",
        min, max
      );

      status = -1;
    }

    else if (cfg->max[0] != '\0' && min == max)
    {
      wrte_log
      (
        "Maximum and minimum memory heap cannot be the same\n"
        "Minimum: '%d'\n"
        "Maximum: '%d'\n",
        min, max
      );

      status = -1;
    }

    if
    (
      strcmp(cfg->mod, "vanilla") != 0 &&
      strcmp(cfg->mod, "fabric") != 0 &&
      strcmp(cfg->mod, "forge") != 0 &&
      strcmp(cfg->mod, "neoforge") != 0 &&
      strcmp(cfg->mod, "quilt") != 0 &&
      strcmp(cfg->mod, "paper") != 0 &&
      strcmp(cfg->mod, "spigot") != 0
    )
    {
      if (cfg->mod[0] == '\0')
      {
        wrte_log("WARNING: Mod loader not specified, assuming Vanilla\n");
        snprintf(cfg->mod, sizeof(cfg->mod), "vanilla");
      }

      else
      {
        wrte_log("WARNING: Unkown mod loader: '%s'\n", cfg->mod);
      }
    }

    if (cfg->jva_vrs[0] == '\0')
    {
      printf("No Java version specified\n");
      status = -1;
    }

    if (cfg->jva_vrs[0] != '\0' && stat(cfg->jva_vrs, &st) != 0)
    {
      wrte_log("Specific Java version not found on system: '%s'\n", cfg->jva_vrs);
      perror(cfg->jva_vrs);
      status = -1;
    }

    if (cfg->exec[0] == '\0')
    {
      wrte_log("Exec not found\n");
      status = -1;
    }

    char exec_test[1024];
    snprintf(exec_test, sizeof(exec_test), "%s/%s", inst_path, cfg->exec);

    if (cfg->exec[0] != '\0' && stat(exec_test, &st) != 0)
    {
      wrte_log("Exec: '%s' does not exist\n", exec_test);
      perror(exec_test);
      status = -1;
    }
  }

  else if (strcmp(cfg->edit, "bedrock") == 0 || strcmp(cfg->edit, "Bedrock") == 0)
  {
    char check_vers[128];
    
    bds_vers_check(check_vers, sizeof(check_vers), cfg);

    if (strcmp(cfg->bds_vers, check_vers) < 0)
    {
      wrte_log
      (
        "WARNING: Server needs to be updated\n\n"

        "Current server version: '%s'\n"
        "Latest BDS version: '%s'\n",
        cfg->ver, check_vers
      );
    }

    else if (strcmp(cfg->bds_vers, check_vers) > 0)
    {
//      wrte_log
//      (
//        "WARNING: Current BDS version is newer than latest BDS version:\n\n"

//        "Current BDS version: '%s'\n"
//        "Latest BDS version: '%s'\n",
//        cfg->bds_vers, check_vers
//      );
    }

    if (cfg->exec[0] == '\0')
    {
      wrte_log("Exec not found\n");
      status = -1;
    }

    char exec_test[1024];
    snprintf(exec_test, sizeof(exec_test), "%s/%s", inst_path, cfg->exec);

    if (cfg->exec[0] != '\0' && stat(exec_test, &st) != 0)
    {
      wrte_log("Exec: '%s' does not exist\n", exec_test);
      perror(exec_test);
      status = -1;
    }
  }

  else if (strcmp(cfg->dmndck, "yes") == 0)
  {
    if (cfg->fpm_sock[0] == '\0')
    {
      printf("PHP sock not found\n");
      status = -1;
    }

    else if (cfg->fpm_sock[0] != '\0' && stat(cfg->fpm_sock, &st) != 0)
    {
      perror(cfg->fpm_sock);
      status = -1;
    }
  }

  else if (cfg->edit[0] == '\0')
  {
    wrte_log("Edition isn't specified\n");
    status = -1;
  }

  else
  {
    wrte_log("Unkown edition: '%s'\n", cfg->edit);
    status = -1;
  }

  return status;
}

void test_all_conf(const char *arg)
{
  DIR *dir = opendir(instances);

  if (dir == NULL)
  {
    wrte_log("Failed to open instance directory\n");
    perror(instances);
    return;
  }

  struct dirent *entry;

  while ((entry = readdir(dir)) != NULL)
  {
    if (entry->d_name[0] == '.') continue;
    
    if (strcmp(entry->d_name, "index.php") == 0 || strcmp(entry->d_name, "index.html") == 0) continue;

    char inst_path[2048];
    char inst_name[1024];
    char pid_path[2048];
    struct stat st;

    snprintf(inst_name, sizeof(inst_name), "%s", entry->d_name);
    snprintf(inst_path, sizeof(inst_path), "%s/%s", instances, inst_name);

    if (stat(inst_path, &st) != 0 || !S_ISDIR(st.st_mode))
    {
      continue;
    }

    inst_conf cfg = {0};

    if (inst_conf_file(inst_name, inst_path, &cfg) != 0) continue;

    if (strcmp(arg, "-T") == 0 || strcmp(arg, "TEST") == 0) list_conf(&cfg);
  }

  closedir(dir);

  return;
}

char
  dmncrft_root[1024],
  instances[1024],
  logs[1024],
  config_dir[1024],
  run_dir[1024],
  os_type[1024],
  jva_path[1024],
  jva_path_end[1024];
//  listen_addr[128],
//  fpm_sock[1024];

int main_conf_file(void)
{
  FILE *fp = fopen(CONF_FILE, "r");

  if (!fp)
  {
    wrte_log("Failed to open config file: '%s'\n", CONF_FILE);
    return -1;
  }

  char token[512];
  int inside_block = 0;

  while(token_reader(fp, token, sizeof(token)))
  {
    if (strcmp(token, "daemoncraft") == 0)
    {
      if (token_reader(fp, token, sizeof(token)) && strcmp(token, "{") == 0)
      {
        inside_block = 1;
      }

      else
      {
        wrte_log("Syntax error: Expected '{' after server\n");
        fclose(fp);
        return -1;
      }
    }

    else if (inside_block)
    {
      if (strcmp(token, "}") == 0)
      {
        inside_block = 0;
        break;
      }

      int directive_handeled = 1;

      if (strcmp(token, "dmncrft_root") == 0)
      {
        if (token_reader(fp, token, sizeof(token)))
        {
          size_t len = strlen(token);
          if (len > 1 && token[len - 1] == '/') token[len - 1] = '\0';
          snprintf(dmncrft_root, sizeof(dmncrft_root), "%s", token);
        }
      }

      else if (strcmp(token, "instances") == 0)
      {
        if (token_reader(fp, token, sizeof(token)))
        {
          size_t len = strlen(token);
          if (len > 1 && token[len - 1] == '/') token[len - 1] = '\0';
          snprintf(instances, sizeof(instances), "%s", token);
        }
      }

      else if (strcmp(token, "logs") == 0)
      {
        if (token_reader(fp, token, sizeof(token)))
        {
          size_t len = strlen(token);
          if (len > 1 && token[len - 1] == '/') token[len - 1] = '\0';
          snprintf(logs, sizeof(logs), "%s", token);
        }
      }

      else if (strcmp(token, "run_dir") == 0)
      {
        if (token_reader(fp, token, sizeof(token)))
        {
          size_t len = strlen(token);
          if (len > 1 && token[len - 1] == '/') token[len - 1] = '\0';
          snprintf(run_dir, sizeof(run_dir), "%s", token);
        }
      }

      else if (strcmp(token, "os_type") == 0)
      {
        if (token_reader(fp, token, sizeof(token)))
        {
          snprintf(os_type, sizeof(os_type), "%s", token);
        }
      }

      else if (strcmp(token, "jva_path") == 0)
      {
        if (token_reader(fp, token, sizeof(token)))
        {
          size_t len = strlen(token);
          if (len > 1 && token[len - 1] == '/') token[len - 1] = '\0';
          snprintf(jva_path, sizeof(jva_path), "%s", token);
        }
      }

      else if (strcmp(token, "jva_path_end") == 0)
      {
        if (token_reader(fp, token, sizeof(token)))
        {
          snprintf(jva_path_end, sizeof(jva_path_end), "%s", token);
        }
      }

      else if (strcmp(token, "listen") == 0)
      {
        if (token_reader(fp, token, sizeof(token)))
        {
//          snprintf(listen_addr, sizeof(listen_addr), "%s", token);
        }
      }

      else if (strcmp(token, "fpm_sock") == 0)
      {
        if (token_reader(fp, token, sizeof(token)))
        {
//          snprintf(fpm_sock, sizeof(fpm_sock), "%s", token);
        }
      }

      else
      {
        directive_handeled = 0;
        char skip_token[256];

        while (token_reader(fp, skip_token, sizeof(skip_token)))
        {
          if (strcmp(skip_token, ";") == 0) break;
        }
      }

      if (directive_handeled)
      {
        if (token_reader(fp, token, sizeof(token)) && strcmp(token, ";") != 0)
        {
          wrte_log("Syntax error: missing ';' after directive\n");
          fclose(fp);
          return -1;
        }
      }
    }

    else
    {
      wrte_log("daemoncraft block could not be found\n");
      fclose(fp);
      return -1;
    }
  }

  fclose(fp);
  return 0;
}

int inst_conf_file(const char *inst_name, const char *inst_path, inst_conf *cfg)
{
  char inst_conf[1024];
  snprintf(inst_conf, sizeof(inst_conf), "%s/%s.conf", inst_path, inst_name);

  if (read_conf(inst_name, inst_conf, cfg) != 0) return -1;

  if (test_conf(inst_name, inst_path, cfg) != 0)
  {
    wrte_log("Testing '%s' failed\n", inst_conf);
    return -1;
  }

  else wrte_log("Testing '%s' success\n", inst_conf);

  return 0;
}