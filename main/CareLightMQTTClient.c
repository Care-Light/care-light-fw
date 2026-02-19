#include "CareLightMQTTClient.h"

static UUID g_uuid;

static MQTT_CLI g_care_light_mqtt_cli = {
    .uri = "mqtt://192.168.254.169"
};

int care_light_mqtt_cli_connect(void)
{
    return mqtt_cli_connect(&g_care_light_mqtt_cli);
}

static bool care_light_mqtt_cli_check_uuid(cJSON* req)
{
    if (req == NULL)
    {
        printf("Cannot parse data\n");
        return false;
    }
    
    cJSON* uuid = cJSON_GetObjectItemCaseSensitive(req, "uuid");
    if (uuid == NULL || !cJSON_IsString(uuid))
    {
        printf("\"uuid\" not defined\n");
        return false;
    }

    if (strncmp(uuid->valuestring, g_uuid, UUID_LEN) != 0)
    {
        return false;
    }

    return true;
}

static void care_light_mqtt_event_handle(char* topic_data, int topic_len, char* data, int data_len)
{
    // TODO: check topic
    // device/pair
    // device/pair/light
    // device/light

    cJSON* req = cJSON_Parse(data);
    cJSON* res = NULL;

    if (strncmp(topic_data, "device/status", topic_len) == 0)
    {
        if (!care_light_mqtt_cli_check_uuid(req))
        {
            goto END;
        }
        modules_send(CARE_LIGHT_MOD, CARE_LIGHT_STATUS, NULL, 0); 
    }

    if (strncmp(topic_data, "device/light", topic_len) == 0)
    {
        if (!care_light_mqtt_cli_check_uuid(req))
        {
            goto END;
        }

        cJSON* enable = cJSON_GetObjectItemCaseSensitive(req, "enable");
        if (enable != NULL && cJSON_IsBool(enable))
        {
            if (enable->valueint)
            {
                printf("Turning heart light ON\n");
                modules_send(CARE_LIGHT_MOD, CARE_LIGHT_ON, NULL, 0);
            }
            else
            {
                printf("Turning heart light OFF\n");
                modules_send(CARE_LIGHT_MOD, CARE_LIGHT_OFF, NULL, 0);
            }
        }
    }

END:
    cJSON_Delete(req);
    cJSON_Delete(res);
}

static void care_light_mqtt_event_handler(void *handler_args, esp_event_base_t base, int32_t event_id, void* event_data)
{
    esp_mqtt_event_handle_t event = event_data;
    switch ((esp_mqtt_event_id_t) event_id)
    {
        case MQTT_EVENT_CONNECTED:
        {
            printf("MQTT CONNECTED\n");
            mqtt_cli_subscribe(&g_care_light_mqtt_cli, "device/light");
            mqtt_cli_subscribe(&g_care_light_mqtt_cli, "device/status");
        } break;
        case MQTT_EVENT_DISCONNECTED:
        {
            printf("MQTT DISCONNECTED\n");
        } break;
        case MQTT_EVENT_DATA:
        {
            printf("%.*s\r\n", event->topic_len, event->topic);
            printf("%.*s\r\n", event->data_len, event->data);
            care_light_mqtt_event_handle(event->topic, event->topic_len, event->data, event->data_len);
        } break;
        default:
            break;
    }
}

static void care_light_mqtt_cli_handle_status(cJSON* res, uint8_t* buffer, int buffer_len)
{
    if (buffer_len != sizeof(CareLightStatus))
    {
        printf("Buffer length incorrect\n");
        goto END;
    }

    CareLightStatus* care_light_status = (CareLightStatus*) buffer;
    res = cJSON_CreateObject();
    if (res == NULL)
    {
        printf("Cannot create response JSON\n");
        goto END;
    }

    cJSON* enable = cJSON_CreateBool(care_light_status->enable);
    if (enable == NULL)
    {
        printf("\"enable\" not found\n");
        cJSON_Delete(enable);
        goto END;
    }
    cJSON_AddItemToObject(res, "enable", enable);

    char* res_string = cJSON_Print(res);
    if (res_string == NULL)
    {
        goto END;
    }
    printf("%s\n", res_string);
    mqtt_cli_publish(&g_care_light_mqtt_cli, "device/res/status", res_string, strlen(res_string));

END:
    cJSON_Delete(res);
}

static int care_light_mqtt_cli_handle(int cmd, uint8_t* buffer, int buffer_len)
{
    cJSON* res = NULL;
    switch (cmd)
    {
        case CARE_LIGHT_STATUS:
        {
           care_light_mqtt_cli_handle_status(res, buffer, buffer_len);
        } break;
        default: break;
    }
    return ESP_OK;
}

static int care_light_mqtt_cli_start(void)
{
    mqtt_cli_register_event_handler(&g_care_light_mqtt_cli, care_light_mqtt_event_handler);
    care_light_mqtt_cli_connect();
    return ESP_OK;
}

static int care_light_mqtt_cli_init(void)
{
    return mqtt_cli_init(&g_care_light_mqtt_cli);
}

int care_light_mqtt_cli_main(void)
{
    get_uuid(g_uuid);
    static MODULE care_light_mqtt_module = {
        .id = CARE_LIGHT_MQTT_MOD,
        .name = CARE_LIGHT_MQTT_CLIENT_MOD_NAME,
        .init = care_light_mqtt_cli_init,
        .start = care_light_mqtt_cli_start,
        .handle = care_light_mqtt_cli_handle
    };
    return modules_register(&care_light_mqtt_module);
}
