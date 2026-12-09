/*
 * Copyright (C) Sizable Splash
 */


/* Portable Headers    Chapters listed from C Programming A Modern Approach Second Edition by K. N. King */
#include <stdio.h>    // standard library. introduced in Chapter 2 p.10
#include <stdlib.h>   // general utils. introduced chapter 21 p.533
#include <string.h>   // chapter 13 p.277
#include <ctype.h>      // transform characters. Introduced in Chapter 23.5

/* POSIX Headers    Chapters from The Linux Programming Interface by Michael Kerrisk*/
#include <unistd.h>     // system calls. introduced in Chapter 3
#include <dirent.h>     // directory operations. introduced in Chapter 18
#include <ifaddrs.h>    // network interface addresses. introduced in Chapter 59
#include <sys/stat.h>   // file metadata and permissions. introduced in Chapter 4 / Chapter 15
#include <sys/types.h>  // system types like pid_t and size_t. introduced in Chapter 3
#include <arpa/inet.h>  // IPv4/IPv6 address manipulation. introduced in Chapter 59
#include <sys/socket.h> // core socket operations. introduced in Chapter 56
#include <sys/un.h>
#include <netinet/in.h> // internet domain addresses. introduced in Chapter 59

#define SPYDRFLY_VERSION "0.6.0"  // Direct fork of this SpyderFly version

/* HTML Stuff */
#define HEADER "HTTP/1.1 200 OK\r\nContent-Type: text/html; charset=UTF-8\r\n\r\n"


/*
 * Copy of some of NGINX's HTML
 *
 * Copyright (C) NGINX
 *
 */
#define NOT_FOUND "HTTP/1.1 404 Not Found\r\n" "Content-Type: text/html; charset=UTF-8\r\n" "Connection: close\r\n\r\n" "<html>\n  <head>\n    <title>SpyderFly Site Not Found</title>\n  </head>\n\n" "  <body>\n    <center><h1>SpyderFly Site Not Found</h1></center>\n" "    <hr>\n" "    <center>Visit <a href=\"https://spyderfly.sizablesplash.com/support/\">https://spyderfly.sizablesplash.com/support/</a> for support</center>\n  </body>\n</html>"
#define NO_INDEX "HTTP/1.1 404 Not Found\r\n" "Content-Type: text/html; charset=UTF-8\r\n" "Connection: close\r\n\r\n" "<html>\n  <head>\n    <title>SpyderFly - Index Not Found</title>\n  </head>\n\n" "  <body>\n    <center><h1>Index Not found</h1></center>\n" "    <hr>\n" "    <center>Visit <a href=\"https://spyderfly.sizablesplash.com\">https://spyderfly.sizablesplash.com</a> for support and info</center>\n  </body>\n</html>"

extern char root[256];
extern char port[10];

/* Commands */
int spydrfly_conf(void);
int site_bind(void);
int web_upstream(int sockfd);

//void handle_fastcgi_request(int clientfd, SSL *ssl, const char *script_filename, const char *site_root, const char *uri, const char *method);
void handle_fastcgi_request(int clientfd, const char *script_filename, const char *site_root, const char *uri, const char *method);