#ifndef MODULE_H
#define MODULE_H

#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#include "FileSystem.h"
#include "CoreDefines.h"
#include "RTOSDefines.h"
#include "Console.h"

#define MAX_NUM_MODULES 16

typedef struct _module
{
    int id;
    const char* name;
    int (*init) (void);
    int (*load) (char*, int);
    int (*start) (void);
    int (*stop) (void);
    int (*handle) (int, uint8_t*, int);
    int (*debug) (int, char**);
} MODULE;

typedef struct _module_msg
{
    int id;
    int module_cmd;
    uint8_t buffer[255];
    int buffer_len;
} MODULE_MSG;

int modules_register(MODULE* module);
void modules_start(void);
void modules_send(int id, int module_cmd, uint8_t* buffer, int buffer_len);
void modules_load_config(void);
void modules_save_config(int id, char* buffer, int buffer_len);
void modules_register_debug_cmds(void);

#endif
