#ifndef PROJECT_DEFINES_H
#define PROJECT_DEFINES_H

#include <stdbool.h>
#include "CoreDefines.h"

enum ProjectTasks
{
    CARE_LIGHT_TASK = NUM_CORE_TASK
};

enum ProjectModules
{
    CARE_LIGHT_MOD = NUM_CORE_MOD,
    CARE_LIGHT_HTTP_SERVER_MOD,
    CARE_LIGHT_MQTT_MOD,
};

enum CareLightCmds
{
    CARE_LIGHT_ON = 0,
    CARE_LIGHT_OFF,
    CARE_LIGHT_STATUS
};

typedef struct _care_light_status
{
    bool enable;
} CareLightStatus;

#endif
