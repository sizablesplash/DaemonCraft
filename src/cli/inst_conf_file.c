/*
 * Copyright (C) SizableSplash 2026
 */

#include "../daemoncraft.h"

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
      printf("Config read:\n\n"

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
      printf("Config read:\n\n"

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
    printf("Config read:\n\n"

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
    printf("Unkown edition: '%s'\n", cfg->edit);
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
      */

      printf("\n");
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
      printf("No valid minimum ram allocation config found\n");
      status = -1;
    }

    if (cfg->max[0] == '\0')
    {
      printf("No maximum ram allocation found\n");
      status = -1;
    }

    char *check1, *check2;

    if (cfg->min[0] != '\0' && strncmp(cfg->min, "-Xms", 4) != 0)
    {
      printf
      (
        "Needed parameters: '-Xms'\n"
        "Currently: '%s'\n",
        cfg->min
      );

      status = -1;
    }

    if (cfg->max[0] != '\0' && strncmp(cfg->max, "-Xmx", 4) != 0)
    {
      printf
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
      printf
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
      printf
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
        printf("WARNING: Mod loader not specified, assuming Vanilla\n");
        snprintf(cfg->mod, sizeof(cfg->mod), "vanilla");
      }

      else
      {
        printf("WARNING: Unkown mod loader: '%s'\n", cfg->mod);
      }
    }

    if (cfg->jva_vrs[0] == '\0')
    {
      printf("No Java version specified\n");
      status = -1;
    }

    if (cfg->jva_vrs[0] != '\0' && stat(cfg->jva_vrs, &st) != 0)
    {
      printf("Specific Java version not found on system: '%s'\n", cfg->jva_vrs);
      status = -1;
    }

    if (cfg->exec[0] == '\0')
    {
      printf("Exec not found\n");
      status = -1;
    }

    char exec_test[1024];
    snprintf(exec_test, sizeof(exec_test), "%s/%s", inst_path, cfg->exec);

    if (cfg->exec[0] != '\0' && stat(exec_test, &st) != 0)
    {
      printf("Exec: '%s' does not exist\n", exec_test);
      status = -1;
    }
  }

  else if (strcmp(cfg->edit, "bedrock") == 0 || strcmp(cfg->edit, "Bedrock") == 0)
  {
    char check_vers[128];
    
    bds_vers_check(check_vers, sizeof(check_vers), cfg);

    if (strcmp(cfg->bds_vers, check_vers) < 0)
    {
      printf
      (
        "WARNING: Server needs to be updated\n\n"

        "Current server version: '%s'\n"
        "Latest BDS version: '%s'\n",
        cfg->ver, check_vers
      );
    }

    else if (strcmp(cfg->bds_vers, check_vers) > 0)
    {
      printf
      (
        "WARNING: Current BDS version is newer than latest BDS version:\n\n"

        "Current BDS version: '%s'\n"
        "Latest BDS version: '%s'\n",
        cfg->bds_vers, check_vers
      );
    }

    if (cfg->exec[0] == '\0')
    {
      printf("Exec not found\n");
      status = -1;
    }

    char exec_test[1024];
    snprintf(exec_test, sizeof(exec_test), "%s/%s", inst_path, cfg->exec);

    if (cfg->exec[0] != '\0' && stat(exec_test, &st) != 0)
    {
      printf("Exec: '%s' does not exist\n", exec_test);
      status = -1;
    }
  }

  else if (strcmp(cfg->daemondeck, "yes") == 0)
  {
    printf("Do something\n");
  }

  else if (cfg->edit[0] == '\0')
  {
    printf("Edition isn't specified\n");
    status = -1;
  }

  else
  {
    printf("Unkown edition: '%s'\n", cfg->edit);
    status = -1;
  }

  return status;
}

void test_all_conf(const char *arg)
{
  DIR *dir = opendir(instances);
  if (dir == NULL)
  {
    printf("Failed to open instance directory\n");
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

int read_conf(const char *inst_path, const char *inst_name, const char *inst_conf_path, FILE *fp, inst_conf *cfg)
{
  if (!fp)
  {
    printf("Failed to open instance config at '%s'\n", inst_conf_path);
    return -1;
  }

  char token[512];
  int inside_block = 0;
  int mod_loader = 0;
  int startup = 0;

  while(token_reader(fp, token, sizeof(token)))
  {
    if (strcmp(token, "server") == 0)
    {
      if (token_reader(fp, token, sizeof(token)) && strcmp(token, "{") == 0)
      {
        inside_block = 1;
      }

      else
      {
        printf("Syntax error: Expected '{' after server\n");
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

      if (strcmp(token, "daemondeck") == 0)
      {
        if (token_reader(fp, token, sizeof(token)))
        {
          snprintf(cfg->daemondeck, sizeof(cfg->daemondeck), "%s", token);

          if (strcmp(cfg->daemondeck, "yes") == 0)
          {
            printf("DaemonDeck found\n");
          }
        }
      }

      else if (strcmp(token, "web_server") == 0)
      {
        if (token_reader(fp, token, sizeof(token)))
        {
          snprintf(cfg->web_server, sizeof(cfg->web_server), "%s", token);
        }
      }

      else if (strcmp(token, "name") == 0)
      {
        if (token_reader(fp, token, sizeof(token)))
        {
          snprintf(cfg->name, sizeof(cfg->name), "%s", token);
        }
      }

      else if (strcmp(token, "edition") == 0)
      {
        if (token_reader(fp, token, sizeof(token)))
        {
          snprintf(cfg->edit, sizeof(cfg->edit), "%s", token);
        }

        else
        {
          printf("Config does not contain edition\n");
          fclose(fp);
          return -1;
        }
      }

      else if (strcmp(token, "version") == 0)
      {
        if (token_reader(fp, token, sizeof(token)))
        {
          snprintf(cfg->ver, sizeof(cfg->ver), "%s", token);
        }

        else
        {
          printf("Config does not contain version\n");
          fclose(fp);
          return -1;
        }
      }

      else if (strcmp(token, "bds_vers") == 0)
      {
        if (token_reader(fp, token, sizeof(token)))
        {
          snprintf(cfg->bds_vers, sizeof(cfg->bds_vers), "%s", token);
        }
      }

      else if (strcmp(token, "min_ram") == 0)
      {
        if (token_reader(fp, token, sizeof(token)))
        {
          snprintf(cfg->min, sizeof(cfg->min), "%s", token);
        }

        else
        {
          if (strcmp(cfg->edit, "java") == 0 || strcmp(cfg->edit, "Java") == 0)
          {
            printf("Config must contain minimum ram\n");
            fclose(fp);
            return -1;
          }
        }
      }

      else if (strcmp(token, "max_ram") == 0)
      {
        if (token_reader(fp, token, sizeof(token)))
        {
          snprintf(cfg->max, sizeof(cfg->max), "%s", token);
        }

        else
        {
          if (strcmp(cfg->edit, "java") == 0 || strcmp(cfg->edit, "Java") == 0)
          {
            printf("Config must contain maximum ram\n");
            fclose(fp);
            return -1;
          }
        }
      }

      else if (strcmp(token, "mod_loader") == 0)
      {
        if (token_reader(fp, token, sizeof(token)) == 0)
        {
          snprintf(cfg->mod, sizeof(cfg->mod), "%s", token);
        }
      }

      else if (strcmp(token, "loader_vers") == 0)
      {
        if (token_reader(fp, token, sizeof(token)))
        {
          snprintf(cfg->mod_vers, sizeof(cfg->mod_vers), "%s", token);
        }
      }

      else if (strcmp(token, "installer_vers") == 0)
      {
        if (token_reader(fp, token, sizeof(token)))
        {
          snprintf(cfg->mod_installer, sizeof(cfg->mod_installer), "%s", token);
        }
      }

      else if (strcmp(token, "exec") == 0)
      {
        if (token_reader(fp, token, sizeof(token)))
        {
          snprintf(cfg->exec, sizeof(cfg->exec), "%s", token);
        }
      }

      else if (strcmp(token, "jdk_vers") == 0)
      {
        if (token_reader(fp, token, sizeof(token)))
        {
          snprintf(cfg->jva_vrs, sizeof(cfg->jva_vrs), "%s", token);
        }
      }

      else if (strcmp(token, "on_boot") == 0)
      {
        if (token_reader(fp, token, sizeof(token)))
        {
          snprintf(cfg->on_boot, sizeof(cfg->on_boot), "%s", token);
        }
      }

      else if (strcmp(token, "cli") == 0)
      {
        if (token_reader(fp, token, sizeof(token)))
        {
          snprintf(cfg->nogui, sizeof(cfg->nogui), "%s", token);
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
          printf("Syntax error: missing ';' after directive\n");
          fclose(fp);
          return -1;
        }
      }
    }

    else
    {
      printf("server block could not be found\n");
      fclose(fp);
      return -1;
    }
  }

  fclose(fp);
  return 0;
}

char
  dmncrft_root[1024],
  instances[1024],
  logs[1024],
  config_dir[1024],
  run_dir[1024],
  os_type[1024],
  jva_path[1024],
  jva_path_end[1024],
  listen_addr[128],
  fpm_sock[1024];

int main_conf_file(void)
{
  FILE *fp = fopen(CONF_FILE, "r");

  if (!fp)
  {
    printf("Failed to open config file: '%s'\n", CONF_FILE);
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
        printf("Syntax error: Expected '{' after server\n");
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
          if (dmncrft_root[0] != '\0') snprintf(instances, sizeof(instances), "%s/%s", dmncrft_root, token);
        }
      }

      else if (strcmp(token, "logs") == 0)
      {
        if (token_reader(fp, token, sizeof(token)))
        {
          size_t len = strlen(token);
          if (len > 1 && token[len - 1] == '/') token[len - 1] = '\0';
          if (dmncrft_root[0] != '\0') snprintf(logs, sizeof(logs), "%s/%s", dmncrft_root, token);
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
          snprintf(listen_addr, sizeof(listen_addr), "%s", token);
        }
      }

      else if (strcmp(token, "fpm_sock") == 0)
      {
        if (token_reader(fp, token, sizeof(token)))
        {
          snprintf(fpm_sock, sizeof(fpm_sock), "%s", token);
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
          printf("Syntax error: missing ';' after directive\n");
          fclose(fp);
          return -1;
        }
      }
    }

    else
    {
      printf("daemoncraft block could not be found\n");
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
  FILE *fp = fopen(inst_conf, "r");

  if (read_conf(inst_path, inst_name, inst_conf, fp, cfg) != 0)
  {
//    printf("Error with config\n");
    return -1;
  }

  if (test_conf(inst_name, inst_path, cfg) != 0)
  {
    printf("Testing '%s' failed\n", inst_conf);
    return -1;
  }

  else printf("Testing '%s' success\n", inst_conf);

  return 0;
}