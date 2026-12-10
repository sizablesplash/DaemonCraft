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

int pid_file(const char *inst_path, const char *inst_name, FILE *fp, char *pid_char)
{
  if (!fp)
  {
    printf("PID file does not exist. Instance may not be running.\n");
    return -1;
  }

  char token[512];

  while(token_reader(fp, token, sizeof(token)))
  {
    if (strcmp(token, "pid") == 0)
    {
      if (token_reader(fp, token, sizeof(token)))
      {
//        pid_char = token;
//        printf("PID token: '%s'\nPID char: '%s'\n", token, pid_char);
        snprintf(pid_char, sizeof(pid_char), "%s", token);
      }

      break;
    }

    else
    {
      printf("PID not found\n");
      fclose(fp);
      return -1;
    }
  }

  fclose(fp);

  return 0;
}

int read_conf(const char *inst_path, const char *inst_name, inst_conf *cfg)
{
  char inst_conf[1024];
  snprintf(inst_conf, sizeof(inst_conf), "%s/%s.conf", inst_path, inst_name);
  FILE *fp = fopen(inst_conf, "r");

  if (!fp)
  {
    printf("Failed to open instance config at '%s'\n", inst_conf);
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

      if (strcmp(token, "name") == 0)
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

      if (strcmp(token, "mod_loader") == 0)
      {
        if (token_reader(fp, token, sizeof(token)) && strcmp(token, "{") == 0)
        {
//          snprintf(cfg->mod, sizeof(cfg->mod), "%s", token);
          mod_loader = 1;
        }
      }

      if (strcmp(token, "startup") == 0)
      {
        if (token_reader(fp, token, sizeof(token)) && strcmp(token, "{") == 0)
        {
          startup = 1;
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

      if (mod_loader)
      {
        if (strcmp(token, "}") == 0)
        {
          mod_loader = 0;
        }

        else if (strcmp(token, "loader_name") == 0)
        {
          if (token_reader(fp, token, sizeof(token)))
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

        else
        {
          directive_handeled = 0;
          char skip_token[256];

          while (token_reader(fp, skip_token, sizeof(skip_token)))
          {
            if (strcmp(skip_token, ";") == 0) break;
          }
        }
      }

      if (startup)
      {
        if (strcmp(token, "}") == 0)
        {
          startup = 0;
        }

        if (strcmp(token, "exec") == 0)
        {
          if (token_reader(fp, token, sizeof(token)))
          {
            snprintf(cfg->exec, sizeof(cfg->exec), "%s", token);
          }
        }

        if (strcmp(token, "java_vers") == 0)
        {
          if (token_reader(fp, token, sizeof(token)))
          {
            snprintf(cfg->jva_vrs, sizeof(cfg->jva_vrs), "%s", token);
          }
        }

        if (strcmp(token, "cli") == 0)
        {
          if (token_reader(fp, token, sizeof(token)))
          {
            snprintf(cfg->nogui, sizeof(cfg->nogui), "%s", token);
          }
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

int inst_conf_file(const char *inst_name, const char *inst_path)
{
  inst_conf cfg = {0};

  if (read_conf(inst_path, inst_name, &cfg) != 0)
  {
    printf("Error with config\n");
    return -1;
  }

  else printf("Sucessfully read config\n");

  if (strcmp(cfg.edit, "java") == 0 || strcmp(cfg.edit, "Java") == 0)
  {
    char *check1, *check2;

    if (strncmp(cfg.min, "-Xms", 4) == 0) check1 = cfg.min + 4;
    else check1 = cfg.min;

    if (strncmp(cfg.max, "-Xmx", 4) == 0) check2 = cfg.max + 4;
    else check2 = cfg.max;

    if (strcmp(check1, check2) > 0)
    {
      printf(
        "Maximum memory heap cannot be smaller than the minimum\n"
        "Minimim: '%s'\n"
        "Maximum: '%s'\n",
        cfg.min, cfg.max
      );

      return -1;
    }

    else if (strcmp(check1, check2) == 0)
    {
      printf(
        "Maximum and minimum memory heap cannot be the same\n"
        "Minimum: '%s'\n"
        "Maximum: '%s'\n",
        check1, check2
      );

      return -1;
    }

    if (strcmp(cfg.ver, "vanilla") == 0 || strcmp(cfg.ver, "Vanilla") == 0)
      printf(
        "Config read:\n\n"

        "  Edition: '%s'\n"
        "  Version: '%s'\n"
        "  Min memory heap: '%s'\n"
        "  Max memory heap: '%s'\n"

        "  exec: '%s'\n"
        "  JDK version: '%s'\n"
        "  \n"
        
        "\n",
        cfg.edit, cfg.ver, cfg.min, cfg.max,
        cfg.exec, cfg.jva_vrs
      );

    else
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
        cfg.edit, cfg.ver, cfg.min, cfg.max, cfg.mod,
        cfg.exec, cfg.jva_vrs
      );

    if (strt_inst(inst_name, inst_path, cfg.edit, cfg.ver, cfg.mod, cfg.min, cfg.max) < 0)
    {
      printf("Failed to start instance '%s'\n", inst_name);
      return -1;
    }

    else printf("Sucessfully started '%s'\n", inst_name);
  }

  else if (strcmp(cfg.edit, "bedrock") == 0 || strcmp(cfg.edit, "Bedrock") == 0)
  {
    printf(
      "Config read:\n\n"

      "  Edition: %s\n"
      "  Version: %s\n"
      
      "\n",
      cfg.edit, cfg.ver
    );

    if (strt_inst(inst_name, inst_path, cfg.edit, cfg.ver, NULL, NULL, NULL) < 0)
    {
      printf("Failed to start instance '%s'\n", inst_name);
      return -1;
    }

    else printf("Sucessfully started instance '%s'\n", inst_name);
  }

  else
  {
    printf("Unkown edition: '%s'\n", cfg.edit);
    return -1;
  }



  return 0;
}