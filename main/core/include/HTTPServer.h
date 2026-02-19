#ifndef HTTP_SERVER_H
#define HTTP_SERVER_H

#include "esp_log.h"
#include "esp_http_server.h"

#define HTTP_SERVER_TAG "http_server"

int http_server_start(httpd_uri_t* uris, int uri_count);

#endif