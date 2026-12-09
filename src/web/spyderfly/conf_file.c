/*
 * Copyright (C) Sizable Splash
 */

#include "../../daemoncraft.h"

typedef struct
{
  char domain[128];
  char port[10];
  char root[128];
  char index[128];
} ServerConfig;

char root[256];
char port[10];

int nxt_tkn(FILE *fp, char *buf, size_t max_len)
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
      if (c == '"')
      {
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

int parse_conf(ServerConfig *config)
{
  FILE *fp = fopen(CONF_FILE, "r");
  if (!fp)
  {
    printf("Failed to open config file: %s\n", CONF_FILE);
    return -1;
  }

  char token[256];
  int inside_server_block = 0;

  while (nxt_tkn(fp, token, sizeof(token)))
  {
    if (strcmp(token, "server") == 0)
    {
      if (nxt_tkn(fp, token, sizeof(token)) && strcmp(token, "{") == 0)
      {
        inside_server_block = 1;
      }
      else
      {
        printf("Syntax error: expected '{' after server\n");
        fclose(fp);
        return -1;
      }
    } 
    else if (inside_server_block)
    {
      if (strcmp(token, "}") == 0)
      {
        inside_server_block = 0;
        break;
      }

      int directive_handled = 1;

      if (strcmp(token, "listen") == 0)
      {
        if (nxt_tkn(fp, token, sizeof(token)))
        {
          snprintf(port, sizeof(port), "%s", token);
        }
      } 
      
      else if (strcmp(token, "root") == 0)
      {
        if (nxt_tkn(fp, token, sizeof(token)))
        {
          size_t len = strlen(token);
          if (len > 1 && token[len - 1] == '/') token[len - 1] = '\0';
          snprintf(root, sizeof(root), "%s", token);
        }
      }

//      TODO: // add smth for location & PHP

      else
      {
        directive_handled = 0;
        char skip_token[256];
        while (nxt_tkn(fp, skip_token, sizeof(skip_token)))
        {
          if (strcmp(skip_token, ";") == 0) break;
        }
      }

      if (directive_handled)
      {
        if (nxt_tkn(fp, token, sizeof(token)) && strcmp(token, ";") != 0)
        {
          printf("Syntax error: missing ';' after directive\n");
          fclose(fp);
          return -1;
        }
      }
    }
    else
    {
      printf("Could not find server block\n");
      return -1;
    }
  }
  fclose(fp);
  return 0;
}

int spydrfly_conf(void)
{
  ServerConfig cfg = {0};

  if (parse_conf(&cfg) == 0)
  {
    printf("Successfully Parsed Config:\n"
      "  Port:        %s\n"
      "  Root:        %s\n\n",
      port, root
    );
  }

  else
  {
    printf("Error in main config\n");
    return -1;
  }

  if (site_bind() != 0) return -1;

  return 0;
}