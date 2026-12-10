/*
 * Copyright (C) SizableSplash 2026
 */

#include "../daemoncraft.h"

struct buffer
{
  char data[256];
  size_t len;
};

static size_t write_cb(char *ptr, size_t size, size_t nmemb, void *userdata)
{
  struct buffer *buf = userdata;
  size_t n = size * nmemb;

  if (n >= sizeof(buf->data) - buf->len) return 0;

  memcpy(buf->data + buf->len, ptr, n);
  buf->len += n;
  buf->data[buf->len] = '\0';
  return n;
}

void get_ipv4(void)
{
  struct buffer ip = {0};

  if (curl_global_init(CURL_GLOBAL_DEFAULT) != CURLE_OK)
  {
    printf("curl_global_init failed\n");
    return;
  }

  CURL *curl = curl_easy_init();
  if (curl)
  {
    curl_easy_setopt(curl, CURLOPT_URL, "https://ifconfig.me/ip");
    curl_easy_setopt(curl, CURLOPT_IPRESOLVE, CURL_IPRESOLVE_V4); /* curl -4 */
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_cb);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, &ip);
    curl_easy_setopt(curl, CURLOPT_FAILONERROR, 1L); /* HTTP >= 400 is an error */
    curl_easy_setopt(curl, CURLOPT_TIMEOUT, 10L);

    CURLcode res = curl_easy_perform(curl);
    
    if (res == CURLE_OK)
    {
      ip.data[strcspn(ip.data, "\r\n")] = '\0';
      printf("ipv4 address: '%s'\n", ip.data);
    }

    else printf("request failed: %s\n", curl_easy_strerror(res));

    curl_easy_cleanup(curl);
  }

  curl_global_cleanup();
}

void find_lan(void)
{
  char lan_ip[256];

  snprintf(lan_ip, sizeof(lan_ip), "127.0.0.1");
  struct ifaddrs *ifaddr, *ifa;
  if (getifaddrs(&ifaddr) == 0)
  {
    for (ifa = ifaddr; ifa != NULL; ifa = ifa->ifa_next)
    {
      if (ifa->ifa_addr == NULL || ifa->ifa_addr->sa_family != AF_INET) continue;

      if
      (
        strcmp(ifa->ifa_name, "lo") == 0 ||
        strncmp(ifa->ifa_name, "wg", 2) == 0 ||
        strncmp(ifa->ifa_name, "tailscale", 9) == 0 ||
        strncmp(ifa->ifa_name, "docker", 6) == 0 ||
        strncmp(ifa->ifa_name, "veth", 4) == 0
      ) continue;

      struct sockaddr_in *pAddr = (struct sockaddr_in *)ifa->ifa_addr;
      inet_ntop(AF_INET, &pAddr->sin_addr, lan_ip, sizeof(lan_ip));

      printf("%s\n", lan_ip);

      break;
    }
    freeifaddrs(ifaddr);
  }
}