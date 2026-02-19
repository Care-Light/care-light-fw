#ifndef CARE_LIGHT_MQTT_CLIENT_H
#define CARE_LIGHT_MQTT_CLIENT_H

#include <stdlib.h>
#include "esp_log.h"
#include "cJSON.h"

#include "UUID.h"
#include "ProjectDefines.h"
#include "MQTTClient.h"
#include "Modules.h"

#define CARE_LIGHT_MQTT_CLIENT_MOD_NAME "care_light_mqtt_cli"

#define CARE_LIGHT_MQTT_DEVICE_TOPIC_LEN 6 + (UUID_LEN * 2) + 1

int care_light_mqtt_cli_main(void);
int care_light_mqtt_cli_connect(void);

#endif
