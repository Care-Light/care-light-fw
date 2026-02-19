/*
 * SPDX-FileCopyrightText: 2010-2022 Espressif Systems (Shanghai) CO LTD
 *
 * SPDX-License-Identifier: CC0-1.0
 */

#include <stdio.h>
#include <inttypes.h>
#include "sdkconfig.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"

#include "cJSON.h"
#include "WiFi.h"
#include "WiFiModule.h"
#include "CareLight.h"
#include "Console.h"
#include "NVM.h"
#include "CareLightHTTPServer.h"
#include "CareLightMQTTClient.h"
#include "MQTTClient.h"
#include "HTTPServer.h"
#include "UUID.h"
// #include "FileSystem.h"

static DEVID g_devid = {0};

static int reboot(int argc, char** argv)
{
    esp_restart();
    return 0;
}

static int get_device_info(int argc, char** argv)
{
    UUID uuid = {0};
    get_uuid(uuid);
    printf("UUID: %s\n", uuid);
    printf("DEV ID: %s\n", g_devid);
    return 0;
}

static int set_log_level(int argc, char** argv)
{
    if (argc != 2)
    {
        // ESP_LOGE("main", "set_log_level:\n0 [DEBUG]\n1 [INFO]");
        return 0;
    }
    // esp_log_level_set("*", )
    return 0;
}

void app_main(void)
{
    esp_log_level_set("*", ESP_LOG_INFO);
    esp_log_level_set("wifi", ESP_LOG_ERROR);
    esp_log_level_set("wifi_init", ESP_LOG_ERROR);

    if (nvm_init() != ESP_OK)
    {
        ESP_LOGE("main", "nvm_init failed");
        return;
    }
/*
    if (file_system_init() != ESP_OK)
    {
        ESP_LOGE("main", "file_system_init failed");
        return;
    }
*/

    if (care_light_main() != ESP_OK)
    {
        ESP_LOGE("main", "care_light_main failed");
        return;
    }

    get_device_id(g_devid);
    wifi_ap_set_net_config(g_devid, "");
    if (wifi_main(WIFI_STA | WIFI_AP) != ESP_OK)
    {
        ESP_LOGE("main", "wifi_sta_main failed");
        return;
    }

    if (care_light_http_server_main() != ESP_OK)
    {
        ESP_LOGE("main", "care_light_http_server_main failed");
        return;
    }

    if (care_light_mqtt_cli_main() != ESP_OK)
    {
        ESP_LOGE("main", "care_light_mqtt_cli_main failed");
        return;
    }

    // modules_load_config();
    modules_start();
    if (console_init() != ESP_OK)
    {
        ESP_LOGE("main", "console_init failed");
        return;
    }
    console_register_cmd("reboot", NULL, NULL, &reboot);
    console_register_cmd("get_device_info", NULL, NULL, &get_device_info);
    modules_register_debug_cmds();
    console_start();
}
