#ifndef CONSOLE_H
#define CONSOLE_H

#include "esp_console.h"
#include "esp_log.h"

#define CONSOLE_TAG "console"

int console_register_cmd(const char* command, const char* help, const char* hint, int (*func) (int, char**));
int console_start(void);
int console_init(void);

#endif