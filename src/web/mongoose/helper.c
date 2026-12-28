/*
 * Mongoose Embedded Web Server
 *
 * Copyright (C) 2004-2013 Sergey Lyubka
 * Copyright (C) 2013-2025 Cesanta Software Limited
 */

#include "../../daemoncraft.h"   // To build, run: cc main.c mongoose.c

// HTTP server event handler function
void ev_handler(struct mg_connection *c, int ev, void *ev_data)
{
  if (ev == MG_EV_HTTP_MSG)
  {
    struct mg_http_message *hm = (struct mg_http_message *) ev_data;
    struct mg_http_serve_opts opts = { .root_dir = dmncrft_root };
    mg_http_serve_dir(c, hm, &opts);
  }
}