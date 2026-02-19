#ifndef PWM_H
#define PMW_H

#include "driver/gpio.h"
#include "driver/ledc.h"
#include "esp_log.h"

typedef struct _pwm {
    gpio_num_t pin;
    ledc_mode_t speed_mode;
    ledc_channel_t channel;
    ledc_timer_t timer;
    uint32_t freq_hz;
    ledc_timer_bit_t duty_resolution;
    uint32_t percent_power;
} PWM;

int pwm_init(PWM pwm);
int pwm_get_duty_cycle(PWM pwm);
int pwm_set_duty_cycle(PWM pwm, uint32_t duty_cycle);
int pwm_set_frequency(PWM pwm, uint32_t freq_hz);
int pwm_set_percent_power(PWM pwm, uint32_t percent);

#endif