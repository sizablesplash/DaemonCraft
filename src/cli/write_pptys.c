/*
 * Copyright (C) Sizable Splash
 */

#include "../daemoncraft.h"

bool tcp_port_in_use(const char *bind_ip, uint16_t port)
{
  int fd = socket(AF_INET, SOCK_STREAM, 0);

  if (fd < 0) return true;

  int opt = 1;
  setsockopt(fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

  struct sockaddr_in addr = {0};
  addr.sin_family = AF_INET;
  addr.sin_port = htons(port);

  if (bind_ip && bind_ip[0] != '\0')
  {
    if (inet_pton(AF_INET, bind_ip, &addr.sin_addr) != 1)
    {
      close(fd);
      return true;
    }
  }

  else addr.sin_addr.s_addr = htonl(INADDR_ANY);

  bool in_use = false;

  if (bind(fd, (struct sockaddr *)&addr, sizeof(addr)) < 0) in_use = (errno == EADDRINUSE || errno == EACCES) ? true : true;

  close(fd);
  return in_use;
}

bool udp_port_in_use(const char *bind_ip, uint16_t port)
{
  int fd = socket(AF_INET, SOCK_DGRAM, 0);

  if (fd < 0) return true;

  struct sockaddr_in addr = {0};
  addr.sin_family = AF_INET;
  addr.sin_port = htons(port);

  if (bind_ip && bind_ip[0] != '\0')
  {
    if (inet_pton(AF_INET, bind_ip, &addr.sin_addr) != 1)
    {
      close(fd);
      return true;
    }
  }

  else addr.sin_addr.s_addr = htonl(INADDR_ANY);

  bool in_use = (bind(fd, (struct sockaddr *)&addr, sizeof(addr)) < 0);
  close(fd);
  return in_use;
}

void write_pptys(const char *inst_path, const char *edition, const char *pptys)
{
  FILE *fp = fopen(pptys, "w");

  if (!fp) return;

  if (strcmp(edition, "java") == 0 || strcmp(edition, "Java") == 0) fprintf(fp, "%s", JVA_DEF_PPTYS);
  else if (strcmp(edition, "bedrock") == 0 || strcmp(edition ,"Bedrock") == 0) fprintf(fp, "%s", BDRK_DEF_PPTYS);

  else
  {
    fclose(fp);
    return;
  }

  fclose(fp);

  int def_port = 0;

  if (strcmp(edition, "java") == 0 || strcmp(edition, "Java") == 0) def_port = 25565;
  else if (strcmp(edition, "bedrock") == 0 || strcmp(edition ,"Bedrock") == 0) def_port = 19132;

  int ok = 0;

  while (1)
  {
    if (def_port >= 65535)
    {
      ok = -1;
      break;
    }

    if (tcp_port_in_use(NULL, def_port) == false && udp_port_in_use(NULL, def_port) == false) break;
    else def_port = def_port + 1;
  }

  if (ok == -1) return;

  FILE *add = fopen(pptys, "a");

  if (add)
  {
    fprintf(add, "server-port=%d", def_port);
    fclose(add);
  }

  return;
}