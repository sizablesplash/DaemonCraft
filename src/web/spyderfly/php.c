/*
 * Copyright (C) Sizable Splash
 */




/* * * * * * * * * * * * * * * * * * * * * * *
 *  Integrate this into SpyderFly eventually *
 * * * * * * * * * * * * * * * * * * * * * * */



#include "spydrfly.h"

//void handle_fastcgi_request(int clientfd, SSL *ssl, const char *script_filename, const char *site_root, const char *uri, const char *method)
void handle_fastcgi_request(int clientfd, const char *script_filename, const char *site_root, const char *uri, const char *method)
{
  int fcgi_sock = socket(AF_UNIX, SOCK_STREAM, 0);
  if (fcgi_sock < 0)
  {
    const char *err = "HTTP/1.1 500 Internal Server Error\r\n\r\nSocket creation failed";
 //   if (ssl) SSL_write(ssl, err, strlen(err));
//    else write(clientfd, err, strlen(err));
    write(clientfd, err, strlen(err));
    return;
  }

  struct sockaddr_un addr;
  memset(&addr, 0, sizeof(addr));
  addr.sun_family = AF_UNIX;
  strncpy(addr.sun_path, "/run/php/php8.5-fpm.sock", sizeof(addr.sun_path) - 1);

  if (connect(fcgi_sock, (struct sockaddr *)&addr, sizeof(addr)) < 0)
  {
    printf("Failed to connect to PHP-FPM socket\n");
    close(fcgi_sock);
    const char *err = "HTTP/1.1 502 Bad Gateway\r\n\r\nPHP-Fpm Connection Failed";
//    if (ssl) SSL_write(ssl, err, strlen(err));
//    else write(clientfd, err, strlen(err));
    write(clientfd, err, strlen(err));
    return;
  }

  // Send HTTP Headers to the client browser
//  if (ssl) SSL_write(ssl, HEADER, strlen(HEADER));
//  else write(clientfd, HEADER, strlen(HEADER));
  write(clientfd, HEADER, strlen(HEADER));

  // Send FastCGI binary records (Begin Request, Params containing SCRIPT_FILENAME, etc.)
  // Read response buffers from fcgi_sock and stream them out via write() or SSL_write()

  close(fcgi_sock);
}