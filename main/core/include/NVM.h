#ifndef NVM_H
#define NVM_H

#include "nvs_flash.h"
#include "esp_log.h"

#define NVM_TAG "nvm"

int nvm_init(void);
int nvm_erase(void);
int nvm_write_str(const char* key, const char* value, size_t length);
int nvm_read_str(const char* key, char* buffer, size_t length);

#endif