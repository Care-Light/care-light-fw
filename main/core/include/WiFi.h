#ifndef WIFI_H
#define WIFI_H

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/event_groups.h"
#include "esp_wifi.h"
#include "esp_log.h"
#include "lwip/ip4_addr.h"
#include "lwip/inet.h"

#include "CoreDefines.h"
#include "RTOSDefines.h"
#include "Modules.h"

#define WIFI_TAG "wifi_mod"

enum WIFI_MODE
{
    WIFI_NAN = 0x00,
    WIFI_STA = 0x01,
    WIFI_AP  = 0x10,
};

typedef struct _wifi_sta_status {
    bool connected;
    uint32_t ip_addr;
} WIFI_STA_STATUS;

typedef struct _wifi_ap_status {
    bool hosted;
    uint32_t ip_addr;
} WIFI_AP_STATUS;

typedef struct _wifi_ap_net_config {
    char ssid[32];
    char password[64];
} WIFI_AP_NET_CONFIG;

// WiFi STA
bool wifi_sta_connect(const char* ssid, const char* password);
void wifi_sta_get_status(WIFI_STA_STATUS* wifi_sta_status);

// WiFi AP
void wifi_ap_set_net_config(const char* ssid, const char* password);
// void wifi_sta_get_status(WIFI_AP_STATUS* wifi_ap_status;

// WiFi
void wifi_set_mode(int wifi_mode);
int wifi_init(void);
int wifi_start(void);

#endif