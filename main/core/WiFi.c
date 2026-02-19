#include "WiFi.h"

#define WIFI_RETRIES 3

#define WIFI_CONNECTED_BIT BIT0
#define WIFI_FAILED_BIT BIT1

static EventGroupHandle_t g_wifi_event_group;

static WIFI_STA_STATUS g_wifi_sta_status;
static WIFI_AP_NET_CONFIG g_wifi_ap_net_config;

static int g_wifi_mode = WIFI_NAN;
static int g_wifi_retries = 0;

static wifi_sta_config_t g_wifi_sta_config = {
    .threshold.authmode = WIFI_AUTH_WPA2_PSK,
    .sae_pwe_h2e = WPA3_SAE_PWE_BOTH
};

static wifi_ap_config_t g_wifi_ap_config = {
    .channel = 1,
    .max_connection = 1,
    .authmode = WIFI_AUTH_OPEN, // WIFI_AUTH_WPA2_PSK
    .pmf_cfg = {
        .required = false
    }
};

static int wifi_netif_init(void)
{
    int ret = esp_netif_init();
    if (ret != ESP_OK)
    {
        ESP_LOGE(WIFI_TAG, "esp_netif_init failed");
        return ret;
    }

    ret = esp_event_loop_create_default();
    if (ret != ESP_OK)
    {
        ESP_LOGE(WIFI_TAG, "esp_event_loop_create_default failed");
    }
    return ret;
}

static void wifi_event_handler(void* arg, esp_event_base_t event_base, int32_t event_id, void* event_data)
{
    if (event_base == WIFI_EVENT)
    {
        if (event_id == WIFI_EVENT_STA_START)
        {
            ESP_LOGI(WIFI_TAG, "Connecting...");
            esp_wifi_connect();
        }
        else if (event_id == WIFI_EVENT_STA_DISCONNECTED)
        {
            xEventGroupSetBits(g_wifi_event_group, WIFI_FAILED_BIT);
        }
        else if (event_id == WIFI_EVENT_AP_STACONNECTED)
        {
            // wifi_event_ap_staconnected_t *event = (wifi_event_ap_staconnected_t *) event_data;
            ESP_LOGI(WIFI_TAG, "Client connected");
        }
        else if (event_id == WIFI_EVENT_AP_STADISCONNECTED)
        {
            // wifi_event_ap_stadisconnected_t *event = (wifi_event_ap_stadisconnected_t *) event_data;
            ESP_LOGI(WIFI_TAG, "Client disconnected");
        }
    }
    else if (event_base == IP_EVENT)
    {
        if (event_id == IP_EVENT_STA_GOT_IP)
        {
            ip_event_got_ip_t* event = (ip_event_got_ip_t*) event_data;
            ESP_LOGI(WIFI_TAG, IPSTR, IP2STR(&event->ip_info.ip));
            g_wifi_sta_status.ip_addr = event->ip_info.ip.addr;
            xEventGroupSetBits(g_wifi_event_group, WIFI_CONNECTED_BIT);
        }
        else if (event_id == IP_EVENT_STA_LOST_IP)
        {
            ESP_LOGE(WIFI_TAG, "Lost IP address");
            g_wifi_sta_status.connected = false;
            // TODO: attempt to reconnect
        }
    }
}

static int wifi_register_event_handlers(void)
{
    esp_event_handler_instance_t instance_wifi;
    esp_event_handler_instance_t instance_ip;

    int ret = esp_event_handler_instance_register(
        WIFI_EVENT,
        ESP_EVENT_ANY_ID,
        &wifi_event_handler,
        NULL,
        &instance_wifi
    );

    if (ret != ESP_OK)
    {
        ESP_LOGE(WIFI_TAG, "WIFI_EVENT event handler cannot be registered");
        return ret;
    }

    ret = esp_event_handler_instance_register(
        IP_EVENT,
        ESP_EVENT_ANY_ID,
        &wifi_event_handler,
        NULL,
        &instance_ip
    );

    if (ret != ESP_OK)
    {
        ESP_LOGE(WIFI_TAG, "IP_EVENT event handler cannot be registered");
    }
    return ret;
}

static void wifi_load_configs(void)
{
    if ((g_wifi_mode & WIFI_STA) == WIFI_STA)
    {
        wifi_sta_config_t wifi_sta_config;
        if (esp_wifi_get_config(WIFI_IF_STA, (wifi_config_t*) &wifi_sta_config) != ESP_OK)
        {
            ESP_LOGE(WIFI_TAG, "Could not load previous WiFi station configs");
        }

        memcpy(g_wifi_sta_config.ssid, wifi_sta_config.ssid, strlen((char*) wifi_sta_config.ssid));
        memcpy(g_wifi_sta_config.password, wifi_sta_config.password, strlen((char*) wifi_sta_config.password));

        if (g_wifi_sta_config.threshold.authmode != wifi_sta_config.threshold.authmode ||
            g_wifi_sta_config.sae_pwe_h2e != wifi_sta_config.sae_pwe_h2e)
        {
            ESP_LOGE(WIFI_TAG, "New WiFi station configurations, updating...");
            esp_wifi_set_config(WIFI_IF_STA, (wifi_config_t*) &g_wifi_sta_config);
        }
    }

    if ((g_wifi_mode & WIFI_AP) == WIFI_AP)
    {
        wifi_ap_config_t wifi_ap_config;
        if (esp_wifi_get_config(WIFI_IF_AP, (wifi_config_t*) &wifi_ap_config) != ESP_OK)
        {
            ESP_LOGE(WIFI_TAG, "Could not load previous WiFi access point configs");
        }

        g_wifi_ap_config.ssid_len = wifi_ap_config.ssid_len;
        memcpy(g_wifi_ap_config.ssid, wifi_ap_config.ssid, wifi_ap_config.ssid_len);
        memcpy(g_wifi_ap_config.password, wifi_ap_config.password, strlen((char*) wifi_ap_config.password));

        bool ap_update_net_config = false;
        if (strcmp((char*) g_wifi_ap_config.ssid, (char*) g_wifi_ap_net_config.ssid) != 0)
        {
            memset(g_wifi_ap_config.ssid, 0, 32);
            g_wifi_ap_config.ssid_len = strlen(g_wifi_ap_net_config.ssid);
            memcpy(g_wifi_ap_config.ssid, g_wifi_ap_net_config.ssid, g_wifi_ap_config.ssid_len);
            ap_update_net_config = true;
        }

        if (strcmp((char*) g_wifi_ap_config.password, (char*) g_wifi_ap_net_config.password) != 0)
        {
            memset(g_wifi_ap_config.password, 0, 64);
            memcpy(g_wifi_ap_config.password, g_wifi_ap_net_config.password, strlen(g_wifi_ap_net_config.password));
            if (*g_wifi_ap_config.password != 0)
            {
                g_wifi_ap_config.authmode = WIFI_AUTH_WPA2_PSK;
            }
            ap_update_net_config = true;
        }

        printf("Soft AP (%d): %s, %s\n", ap_update_net_config, g_wifi_ap_config.ssid, g_wifi_ap_config.password);
        if (ap_update_net_config ||
            g_wifi_ap_config.channel != wifi_ap_config.channel ||
            g_wifi_ap_config.authmode != wifi_ap_config.authmode ||
            g_wifi_ap_config.pmf_cfg.required != wifi_ap_config.pmf_cfg.required)
        {
            ESP_LOGE(WIFI_TAG, "New WiFi access point configurations, updating...");
            esp_wifi_set_config(WIFI_IF_AP, (wifi_config_t*) &g_wifi_ap_config);
        }
    }
}

bool wifi_sta_connect(const char* ssid, const char* password)
{
    if ((g_wifi_mode & WIFI_STA) != WIFI_STA)
    {
        ESP_LOGE(WIFI_TAG, "WiFi not configured to be WiFi station");
        return false;
    }

    esp_wifi_disconnect();
    memset(&g_wifi_sta_status, 0, sizeof(WIFI_STA_STATUS));
    g_wifi_retries = 0;

    if (*ssid != 0 && *password != 0)
    {
        memset(g_wifi_sta_config.ssid, 0, 32);
        memset(g_wifi_sta_config.password, 0, 64);
        memcpy(g_wifi_sta_config.ssid, ssid, strlen(ssid));
        memcpy(g_wifi_sta_config.password, password, strlen(password));
        esp_wifi_set_config(WIFI_IF_STA, (wifi_config_t*) &g_wifi_sta_config);
    }

    printf("Credentials: %s %s\n", g_wifi_sta_config.ssid, g_wifi_sta_config.password);
    ESP_LOGI(WIFI_TAG, "Starting WiFi...");
    esp_wifi_start();

    if (*g_wifi_sta_config.ssid == 0 && *g_wifi_sta_config.password == 0)
    {
        return false;
    }

    EventBits_t wifi_bits = xEventGroupWaitBits(
        g_wifi_event_group,
        WIFI_CONNECTED_BIT | WIFI_FAILED_BIT,
        pdFALSE,
        pdFALSE,
        MS_TO_TICKS(10000)
    );

    if (wifi_bits & WIFI_CONNECTED_BIT)
    {
        ESP_LOGI(WIFI_TAG, "CONNECTED");
        g_wifi_sta_status.connected = true;
        return true;
    }
    ESP_LOGI(WIFI_TAG, "FAILED TO CONNECT");
    return false;
}

void wifi_sta_get_status(WIFI_STA_STATUS* wifi_sta_status)
{
    memcpy(&g_wifi_sta_status, wifi_sta_status, sizeof(WIFI_STA_STATUS));
}

void wifi_set_mode(int wifi_mode)
{
    g_wifi_mode = wifi_mode;
}

void wifi_ap_set_net_config(const char* ssid, const char* password)
{
    if (*ssid != 0)
    {
        memcpy(g_wifi_ap_net_config.ssid, ssid, strlen(ssid));
    }

    if (*password != 0)
    {
        memcpy(g_wifi_ap_net_config.ssid, password, strlen(password));
    }
}

int wifi_init(void)
{
    int ret = wifi_netif_init();
    if (ret != ESP_OK)
    {
        return ret;
    }

    esp_netif_create_default_wifi_sta();
    esp_netif_create_default_wifi_ap();

    wifi_init_config_t wifi_init_config = WIFI_INIT_CONFIG_DEFAULT();
    ret = esp_wifi_init(&wifi_init_config);
    if (ret != ESP_OK)
    {
        ESP_LOGE(WIFI_TAG, "esp_wifi_init failed");
        return ret;
    }

    ret = wifi_register_event_handlers();
    if (ret != ESP_OK)
    {
        return ret;
    }

    esp_wifi_set_mode(WIFI_MODE_APSTA);
    wifi_load_configs();

    g_wifi_event_group = xEventGroupCreate();
    return ret;
}

int wifi_start(void)
{ 
    if ((g_wifi_mode & WIFI_STA) == WIFI_STA)
    {
        wifi_sta_connect("", "");

    }
    else if (g_wifi_mode == WIFI_AP) // WiFi solely acting as access point
    {
        esp_wifi_disconnect();
        esp_wifi_start(); 
    }
    else if (g_wifi_mode == WIFI_NAN)
    {
        ESP_LOGE(WIFI_TAG, "WiFi not configured to any mode");
    }

    if ((g_wifi_mode & WIFI_AP) == WIFI_AP)
    {
        ESP_LOGI(WIFI_TAG, "WiFi AP (access point) started");
        esp_netif_ip_info_t ap_ip;
        esp_netif_t* ap_netif = esp_netif_get_handle_from_ifkey("WIFI_AP_DEF");
        esp_netif_get_ip_info(ap_netif, &ap_ip);
        ESP_LOGI(WIFI_TAG, "AP IP: %lu", ap_ip.ip.addr);
    }

    if ((g_wifi_mode & WIFI_STA) == WIFI_STA)
    {
        ESP_LOGI(WIFI_TAG, "WiFi station started");
    }  
    return ESP_OK;
}