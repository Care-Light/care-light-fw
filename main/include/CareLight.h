#ifndef CARE_LIGHT_H
#define CARE_LIGHT_H

#include <stdlib.h>
#include "driver/gpio.h"
#include "driver/ledc.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#include "ProjectDefines.h"
#include "Color.h"
#include "RTOSDefines.h"
#include "Modules.h"
#include "PWM.h"

#define CARE_LIGHT_MOD_NAME "care_light"
#define CARE_LIGHT_TAG "care_light"

typedef struct _care_light_state {
    bool enable;
    RGB color1;
    RGB color2;
    int interval;
} CARE_LIGHT_STATE;

int care_light_main(void);

#endif
