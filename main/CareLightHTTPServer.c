#include "CareLightHTTPServer.h"

static int ping_handler(httpd_req_t* req)
{
    printf("PING\n");
    const char* resp_str = "PONG";
    httpd_resp_set_status(req, HTTPD_200);
    httpd_resp_send(req, resp_str, strlen(resp_str));
    return ESP_OK;
}

// ping
static const httpd_uri_t g_ping_uri = {
    .uri = "/ping",
    .method = HTTP_GET,
    .handler = ping_handler
};

static httpd_uri_t HTTP_URIS[] = {
    g_ping_uri
};

static int care_light_http_server_start(void)
{
    return http_server_start(HTTP_URIS, 1);
}

int care_light_http_server_main(void)
{
    static MODULE care_light_http_server_module = {
        .id = CARE_LIGHT_HTTP_SERVER_MOD,
        .name = CARE_LIGHT_HTTP_SERVER_MOD_NAME,
        .start = care_light_http_server_start,
    };
    return modules_register(&care_light_http_server_module);
}
