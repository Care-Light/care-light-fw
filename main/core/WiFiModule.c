#include "WiFiModule.h"

static int wifi_sta_connect_cmd(int argc, char** argv)
{
    if (argc != 4)
    {
        printf("[connect] Not enough arguments\n");
        return ESP_OK;
    }
    wifi_sta_connect(argv[2], argv[3]);
    return ESP_OK;
}

static int wifi_sta_restart_cmd(int argc, char** argv)
{
    return wifi_sta_connect("", "");
}

static int wifi_sta_get_status_cmd(int argc, char** argv)
{
    WIFI_STA_STATUS wifi_sta_status;
    wifi_sta_get_status(&wifi_sta_status);
    printf("=== WIFI STA STATUS ===\n");
    printf("status: %s\n", wifi_sta_status.connected ? "CONNECTED" : "NOT CONNECTED");
    printf("ip: %lu\n", wifi_sta_status.ip_addr);
    return ESP_OK;
}

static int wifi_ap_get_status_cmd(int argc, char** argv)
{
    /*
    WIFI_AP_STATUS wifi_sta_status;
    wifi_sta_get_status(&wifi_sta_status);
    printf("=== WIFI AP STATUS ===\n");
    printf("status: %s\n", wifi_sta_status.connected ? "CONNECTED" : "NOT CONNECTED");
    printf("ip: %lu\n", wifi_sta_status.ip_addr);
    */
    return ESP_OK;
}

static int wifi_process_debug(int argc, char** argv)
{
    if (argc <= 1)
    {
        printf("connect [ssid] [password]\n");
        printf("status\n");
        return ESP_OK;
    }

    char* module_cmd = argv[1];
    if (strcmp(module_cmd, "sta_connect") == 0)
    {
        return wifi_sta_connect_cmd(argc, argv);
    }
    if (strcmp(module_cmd, "sta_restart") == 0)
    {
        return wifi_sta_restart_cmd(argc, argv);
    }
    if (strcmp(module_cmd, "sta_status") == 0)
    {
        return wifi_sta_get_status_cmd(argc, argv);
    }
    return ESP_OK;
}

int wifi_main(int wifi_mode)
{
    wifi_set_mode(wifi_mode);
    static MODULE wifi_module = {
        .id = WIFI_MOD,
        .name = WIFI_MOD_NAME,
        .init = wifi_init,
        .start = wifi_start,
        .debug = wifi_process_debug
    };
    return modules_register(&wifi_module);
}
