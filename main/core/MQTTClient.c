#include "MQTTClient.h"


int mqtt_cli_register_event_handler(MQTT_CLI* mqtt_cli, esp_event_handler_t event_handler)
{
    int ret = esp_mqtt_client_register_event(mqtt_cli->client, ESP_EVENT_ANY_ID, event_handler, mqtt_cli->client);
    if (ret != ESP_OK)
    {
        ESP_LOGE(MQTT_CLI_TAG, "esp_mqtt_client_register_event failed");
    }
    return ret;
}

int mqtt_cli_publish(MQTT_CLI* mqtt_cli, const char* topic, const char* data, int len)
{
    int ret = esp_mqtt_client_publish(mqtt_cli->client, topic, data, len, MQTT_QOS_1, 0);
    if (ret == -1)
    {
        ESP_LOGE(MQTT_CLI_TAG, "esp_mqtt_client_publish failed");
    }
    if (ret == -2)
    {
        ESP_LOGE(MQTT_CLI_TAG, "esp_mqtt_client_publish mailbox full");
    }
    return ret;
}

int mqtt_cli_subscribe(MQTT_CLI* mqtt_cli, const char* topic)
{
    int ret = esp_mqtt_client_subscribe_single(mqtt_cli->client, topic, MQTT_QOS_0);
    if (ret == -1)
    {
        ESP_LOGE(MQTT_CLI_TAG, "esp_mqtt_client_subscribe mailbox failed");
    }
    if (ret == -2)
    {
        ESP_LOGE(MQTT_CLI_TAG, "esp_mqtt_client_subscribe mailbox full");
    }
    return ret;
}

int mqtt_cli_init(MQTT_CLI* mqtt_cli)
{
    esp_mqtt_client_config_t mqtt_client_config = {
        .broker.address.uri = mqtt_cli->uri,
    };
    esp_mqtt_client_handle_t client = esp_mqtt_client_init(&mqtt_client_config);
    if (client == NULL)
    {
        ESP_LOGE(MQTT_CLI_TAG, "esp_mqtt_client_init failed");
        return -1;
    }
    else
    {
        mqtt_cli->client = client;
    }
    return ESP_OK;
}

int mqtt_cli_connect(MQTT_CLI* mqtt_cli)
{
    int ret = esp_mqtt_client_start(mqtt_cli->client);
    if (ret != ESP_OK)
    {
        ESP_LOGE(MQTT_CLI_TAG, "esp_mqtt_client_start failed");
    }
    return ret;
}