#ifndef MQTT_CLIENT_H
#define MQTT_CLIENT_H

#include "esp_log.h"
#include "mqtt_client.h"

#define MQTT_QOS_0 0
#define MQTT_QOS_1 1
#define MQTT_QOS_2 2

#define MQTT_CLI_TAG "mqtt_cli"

typedef struct _mqtt_cli {
    const char* uri;
    const char* certificate;
    esp_mqtt_client_handle_t client;
} MQTT_CLI;

int mqtt_cli_register_event_handler(MQTT_CLI* mqtt_cli, esp_event_handler_t event_handler);
int mqtt_cli_publish(MQTT_CLI* mqtt_cli, const char* topic, const char* data, int len);
int mqtt_cli_subscribe(MQTT_CLI* mqtt_cli, const char* topic);
int mqtt_cli_init(MQTT_CLI* mqtt_cli);
int mqtt_cli_connect(MQTT_CLI* mqtt_cli);

#endif