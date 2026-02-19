#include "CareLight.h"

PWM g_RedPWM = {
    GPIO_NUM_33,
    LEDC_HIGH_SPEED_MODE,
    LEDC_CHANNEL_0,
    LEDC_TIMER_0,
    80,
    LEDC_TIMER_12_BIT,
    0
};

PWM g_GreenPWM = {
    GPIO_NUM_25,
    LEDC_HIGH_SPEED_MODE,
    LEDC_CHANNEL_1,
    LEDC_TIMER_0,
    80,
    LEDC_TIMER_12_BIT,
    0
};

PWM g_BluePWM = {
    GPIO_NUM_26,
    LEDC_HIGH_SPEED_MODE,
    LEDC_CHANNEL_2,
    LEDC_TIMER_0,
    80,
    LEDC_TIMER_12_BIT,
    0
};

static CARE_LIGHT_STATE g_care_light_state = {
    .enable = false,
    .color1 = { 108, 25, 176 },
    .color2 = { 242, 237, 85 },
    .interval = 0
};

static void care_light_set_color(RGB rgb)
{
    // TODO: remove this logic
    uint8_t r = 255 - rgb.r;
    uint8_t g = 255 - rgb.g;
    uint8_t b = 255 - rgb.b;

    uint32_t r_val = ((float) r / 255.0) * 100.0;
    uint32_t g_val = ((float) g / 255.0) * 100.0;
    uint32_t b_val = ((float) b / 255.0) * 100.0;
    pwm_set_percent_power(g_RedPWM, r_val);
    pwm_set_percent_power(g_GreenPWM, g_val);
    pwm_set_percent_power(g_BluePWM, b_val);
}

static void care_light_process(void* arg)
{
    RGB* color1 = &g_care_light_state.color1;
    RGB* color2 = &g_care_light_state.color2;
    while (true)
    {
        if (g_care_light_state.enable)
        {
            bool swapped = false;
            float percent = (float) (g_care_light_state.interval / 10000.0);
            if (percent > 1)
            {
                RGB* tmp = color1;
                color1 = color2;
                color2 = tmp;
                g_care_light_state.interval = 0;
                swapped = true;
            }

            if (percent <= 1)
            {
                g_care_light_state.interval += 50;
            }

            if (!swapped)
            {
                RGB new_color = interpolate_colors(*color1, *color2, percent);
                care_light_set_color(new_color);
            }
        }
        else
        {
            RGB off_color = { 0, 0, 0 };
            care_light_set_color(off_color);
        }
        vTaskDelay(MS_TO_TICKS(10));
    }
    vTaskDelete(NULL);
}

static int care_light_start(void)
{
    xTaskCreatePinnedToCore(care_light_process, "care_light_core0", 4096, (void*) CARE_LIGHT_TASK, TASK_PRIO_3, NULL, CORE0);
    return ESP_OK;
}

static int care_light_init(void)
{
    pwm_init(g_RedPWM);
    pwm_init(g_GreenPWM);
    pwm_init(g_BluePWM);

    RGB off_color = { 0, 0, 0 };
    care_light_set_color(off_color);

    ESP_LOGI(CARE_LIGHT_TAG, "heart light init finished");
    return ESP_OK;
}

static int care_light_handle(int cmd, uint8_t* buffer, int buffer_len)
{
    switch (cmd)
    {
        case CARE_LIGHT_ON:
        {
            g_care_light_state.enable = true;
        } break;
        case CARE_LIGHT_OFF:
        {
            g_care_light_state.enable = false;
        } break;
        case CARE_LIGHT_STATUS:
        {
            CareLightStatus status = {
                .enable = g_care_light_state.enable
            };
            modules_send(CARE_LIGHT_MQTT_MOD, CARE_LIGHT_STATUS, (uint8_t*) &status, sizeof(CareLightStatus)); 
        } break;
        default: break;
    }
    return ESP_OK;
}

static int care_light_process_set_rgb_cmd(int argc, char** argv)
{
    if (argc != 5)
    {
        printf("[set_rgb] Not enough arguments\n");
        return ESP_OK;
    }

    char* string_ptr;
    long r = strtol(argv[2], &string_ptr, 10);
    if (string_ptr == argv[2])
    {
        printf("[set_rgb] Cannot process r\n");
        return ESP_OK;
    }

    long g = strtol(argv[3], &string_ptr, 10);
    if (string_ptr == argv[3])
    {
        printf("[set_rgb] Cannot process g\n");
        return ESP_OK;
    }

    long b = strtol(argv[4], &string_ptr, 10);
    if (string_ptr == argv[4])
    {
        printf("[set_rgb] Cannot process b\n");
        return ESP_OK;
    }

    g_care_light_state.color1.r = r;
    g_care_light_state.color1.g = g;
    g_care_light_state.color1.b = b;
    return ESP_OK;
}

static int care_light_process_debug(int argc, char** argv)
{
    if (argc <= 1)
    {
        printf("set_rgb [r] [g] [b]\n");
        return ESP_OK;
    }

    char* module_cmd = argv[1];
    if (strcmp(module_cmd, "set_rgb") == 0)
    {
        return care_light_process_set_rgb_cmd(argc, argv);
    }
    return ESP_OK;
}

int care_light_main(void)
{
    static MODULE care_light_module = {
        .id = CARE_LIGHT_MOD,
        .name = CARE_LIGHT_MOD_NAME,
        .init = care_light_init,
        .start = care_light_start,
        .handle = care_light_handle,
        .debug = care_light_process_debug
    };
    return modules_register(&care_light_module);
}
