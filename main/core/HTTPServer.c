#include "HTTPServer.h"

static httpd_handle_t g_server = NULL;

int http_server_start(httpd_uri_t* uris, int uri_count)
{
    if (g_server != NULL)
    {
        return -1;
    }

    httpd_config_t config = HTTPD_DEFAULT_CONFIG(); 
    config.lru_purge_enable = true;

    if (httpd_start(&g_server, &config) != ESP_OK)
    {
        ESP_LOGE(HTTP_SERVER_TAG, "httpd_start failed");
        return -1;
    }

    ESP_LOGI(HTTP_SERVER_TAG, "Starting HTTP server");
    for (int i = 0; i < uri_count; ++i)
    {
        httpd_uri_t* uri = uris + i;
        if (httpd_register_uri_handler(g_server, uri) == ESP_OK)
        {
            ESP_LOGI(HTTP_SERVER_TAG, "Registerinig uri: %s", uri->uri);
        }
    }
    return ESP_OK;
}