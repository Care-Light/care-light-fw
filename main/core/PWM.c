#include "PWM.h"

static const char* PWM_TAG(gpio_num_t pin)
{
    static char tag[7] = {0};
    sprintf(tag, "pwm(%d)", pin);
    return tag;
}

static uint32_t pwm_get_max_duty_cycle(PWM pwm)
{
    switch (pwm.duty_resolution)
    {
        case LEDC_TIMER_11_BIT: return 1 << 11;
        case LEDC_TIMER_12_BIT: return 1 << 12;
        case LEDC_TIMER_13_BIT: return 1 << 13;
        case LEDC_TIMER_14_BIT: return 1 << 14;
        case LEDC_TIMER_15_BIT: return 1 << 15;
        default: return 1 << 10;
    }
}

int pwm_init(PWM pwm)
{
    ledc_timer_config_t led_timer_config = {
        .duty_resolution = pwm.duty_resolution,
        .freq_hz = pwm.freq_hz,
        .speed_mode = pwm.speed_mode,
        .timer_num = pwm.timer,
        .clk_cfg = LEDC_AUTO_CLK
    };

    ledc_channel_config_t led_channel_config = {
        .channel = pwm.channel,
        .duty = 0,
        .gpio_num = pwm.pin,
        .intr_type = LEDC_INTR_DISABLE,
        .speed_mode = pwm.speed_mode,
        .timer_sel = pwm.timer,
        .hpoint = 0
    };
    pwm.percent_power = 0;

    uint32_t ret = ledc_timer_config(&led_timer_config);
    if (ret != ESP_OK)
    {
        ESP_LOGE(PWM_TAG(pwm.pin), "ledc_timer_config failed to init");
        return ret;
    }

    ret = ledc_channel_config(&led_channel_config);
    if (ret != ESP_OK)
    {
        ESP_LOGE(PWM_TAG(pwm.pin), "ledc_channel_config failed to init");
        return ret;
    }

    ESP_LOGI(PWM_TAG(pwm.pin), "pwm init finished");
    return ret;
}

int pwm_get_duty_cycle(PWM pwm)
{
    return ledc_get_freq(pwm.speed_mode, pwm.timer);
}

int pwm_set_duty_cycle(PWM pwm, uint32_t duty_cycle)
{
    int ret = ledc_set_duty(pwm.speed_mode, pwm.channel, duty_cycle);
    if (ret != ESP_OK)
    {
        ESP_LOGE(PWM_TAG(pwm.pin), "ledc_set_duty failed");
    }

    ret = ledc_update_duty(pwm.speed_mode, pwm.channel);
    if (ret != ESP_OK)
    {
        ESP_LOGE(PWM_TAG(pwm.pin), "ledc_update_duty failed");
    }
    ESP_LOGD(PWM_TAG(pwm.pin), "updated duty cycle to %ld", duty_cycle);
    return ret;
}

int pwm_set_frequency(PWM pwm, uint32_t freq_hz)
{
    int ret = ledc_set_freq(pwm.speed_mode, pwm.timer, freq_hz);
    if (ret != ESP_OK)
    {
        ESP_LOGE(PWM_TAG(pwm.pin), "ledc_update_freq failed");
    }
    ESP_LOGD(PWM_TAG(pwm.pin), "updated frequency to %ld", freq_hz);
    return ret;
}

static uint32_t pwm_convert_percent_to_duty(PWM pwm, uint32_t percent)
{
    uint32_t max_duty = pwm_get_max_duty_cycle(pwm);
    percent = percent > 100 ? 100 : percent;
    uint32_t duty_cycle = (max_duty * percent) / 100;
    if (duty_cycle >= max_duty)
    {
        duty_cycle = max_duty - 1;
    }
    return duty_cycle;
}

int pwm_set_percent_power(PWM pwm, uint32_t percent)
{
    uint32_t new_duty = pwm_convert_percent_to_duty(pwm, percent);
    int ret = pwm_set_duty_cycle(pwm, new_duty);
    if (ret != ESP_OK)
    {
        return ret;
    }
    pwm.percent_power = percent;
    ESP_LOGD(PWM_TAG(pwm.pin), "updated percent power to %ld%%", percent);
    return ret;
}