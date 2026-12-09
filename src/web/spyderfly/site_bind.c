/*
 * Copyright (C) Sizable Splash
 */

#include "../../daemoncraft.h"

int site_bind()
{
  int port_num = atoi(port);
  int opt = 1;
  struct sockaddr_in addr;
  int sockfd = socket(AF_INET, SOCK_STREAM, 0);

  if (sockfd < 0)
  {
    printf("Failed to create socket\n");
    return -1;
  }

  printf("Created socket\n");

  setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

  addr.sin_family = AF_INET;
  addr.sin_port = htons(port_num);
  addr.sin_addr.s_addr = INADDR_ANY;

  if (bind(sockfd, (struct sockaddr *)&addr, sizeof(addr)) < 0)
  {
    printf("Failed to bind port\n");
    return -1;
  }

  printf("Socket binded\n");

  if (listen(sockfd, 10) < 0)
  {
    printf("Failed to listen on port\n");
    return -1;
  }

//  printf("Listening on port %s\n", port);
  printf("Listening on port %d\n", port_num);

  web_upstream(sockfd);

  close(sockfd);
  return 0;
}