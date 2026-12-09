/*
 * Copyright (C) Sizable Splash
 */

#include "../../daemoncraft.h"

int web_upstream(int sockfd)
{
  printf("Site active!\n");
  while (1)
  {
    int clientfd = accept(sockfd, NULL, NULL);

    if (clientfd < 0)
    {
      printf("Failed to accept socket\n");
      continue;
    }

    char request[2048];
    ssize_t bytes_recieved = read(clientfd, request, sizeof(request) - 1);
    if (bytes_recieved <= 0)
    {
      close(clientfd);
      continue;
    }
    request[bytes_recieved] = '\0';

    char method[16], path[256];
    sscanf(request, "%s %s", method, path);

    char target_path[512];
    if (strcmp(path, "/") == 0)
    {
      snprintf(target_path, sizeof(target_path), "%s/index.html", DMNCRFT_ROOT);
    }
    else
    {
      snprintf(target_path, sizeof(target_path), "%s%s", DMNCRFT_ROOT, path);
    }

    printf("Requested path: '%s' -> Mapped to: '%s'\n", path, target_path);
    struct stat st;
    if (stat(DMNCRFT_ROOT, &st) == 0)
    {
      FILE *fts = fopen(target_path, "r");
      if (fts != NULL)
      {
        write(clientfd, HEADER, strlen(HEADER));

        char file_buffer[1024];
        size_t bytes_read;
        while ((bytes_read = fread(file_buffer, 1, sizeof(file_buffer), fts)) > 0) write(clientfd, file_buffer, bytes_read);
        fclose(fts);
      }
      else
      {
        write(clientfd, NO_INDEX, strlen(NO_INDEX));
      }
      close(clientfd);
    }
    if (stat(DMNCRFT_ROOT, &st) != 0)
    {
      write(clientfd, NOT_FOUND, strlen(NOT_FOUND));
    }
  }
}