#ifndef COMMON_DEFINES_H
#define COMMON_DEFINES_H

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#define CORE0 0
#define CORE1 ((CONFIG_FREERTOS_NUMBER_OF_CORES > 1) ? 1 : tskNO_AFFINITY)

#define TASK_PRIO_0 0
#define TASK_PRIO_1 1
#define TASK_PRIO_2 2
#define TASK_PRIO_3 3

#define MS_TO_TICKS(ms) (ms / portTICK_PERIOD_MS)

#endif