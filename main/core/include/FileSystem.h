#ifndef FILE_SYSTEM_H
#define FILE_SYSTEM_H

#include <sys/unistd.h>
#include <sys/stat.h>
#include "esp_log.h"

// TODO: update based on which file system to use
#include "esp_spiffs.h"
#define FILE_SYSTEM_TAG "fs (spiffs)"
#define FILE_SYSTEM_BASE_PATH "/ffs"

typedef struct _file_system_info
{
    bool inited;
    const char* partition_label;
    size_t total;
    size_t used;
} FILE_SYSTEM_INFO;

int  file_system_init(void);
int  file_system_check(void);
bool file_system_file_exists(const char* file);
int  file_system_file_read(const char* file, char* buffer, int* buffer_len);
int  file_system_file_write(const char* file, char* buffer, int buffer_len);

#endif