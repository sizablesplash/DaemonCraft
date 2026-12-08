/*
 * purely reference for now, may or may not be added
 */

#include <stdio.h>
#include <string.h>
#include <curl/curl.h>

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

int get_ipv4(void)
{
  struct buffer ip = {0};
  int status = 1;

  if (curl_global_init(CURL_GLOBAL_DEFAULT) != CURLE_OK)
  {
    printf("curl_global_init failed\n");
    return -1;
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
      status = 0;
    }

    else printf("request failed: %s\n", curl_easy_strerror(res));

    curl_easy_cleanup(curl);
  }

  curl_global_cleanup();
  return status;
}
