#ifndef WIFI_STA_MODULE_H
#define WIFI_STA_MODULE_H

#include <stdio.h>
#include <string.h>
#include "esp_wifi.h"

#include "FileSystem.h"
#include "Wifi.h"

#define WIFI_MOD_NAME "wifi"

int wifi_main(int wifi_mode);

#endif