#include "FileSystem.h"

FILE_SYSTEM_INFO g_file_system_info = {
    .inited = false,
    .partition_label = NULL
};

int file_system_init(void)
{
    esp_vfs_spiffs_conf_t ffs_config = {
        .base_path = FILE_SYSTEM_BASE_PATH,
        .partition_label = NULL,
        .max_files = 10,
        .format_if_mount_failed = true
    };

    int ret = esp_vfs_spiffs_register(&ffs_config);
    if (ret == ESP_FAIL)
    {
        ESP_LOGE(FILE_SYSTEM_TAG, "Failed to mount or format filesystem");
        return ret;
    }
    else if (ret == ESP_ERR_NOT_FOUND)
    {
        ESP_LOGE(FILE_SYSTEM_TAG, "Failed to find partition");
        return ret;
    }
    else if (ret != ESP_OK)
    {
        ESP_LOGE(FILE_SYSTEM_TAG, "Failed to intialize");
        return ret;
    }

    ret = file_system_check();
    if (ret == ESP_OK)
    {
        g_file_system_info.inited = true;
    }
    return ret;
}

int file_system_check(void)
{
    int ret = esp_spiffs_info(g_file_system_info.partition_label, &g_file_system_info.total, &g_file_system_info.used);
    if (ret != ESP_OK)
    {
        ESP_LOGE(FILE_SYSTEM_TAG, "Cannot get filesystem info. Formatting...");
        esp_spiffs_format(g_file_system_info.partition_label);
        return ret;
    }

    ESP_LOGE(FILE_SYSTEM_TAG, "Filesystem (used: %d, total: %d)", g_file_system_info.used, g_file_system_info.total);
    if (g_file_system_info.used > g_file_system_info.total)
    {
        ESP_LOGW(FILE_SYSTEM_TAG, "Number of used bytes larger than total. Checking filesystem...");
        ret = esp_spiffs_check(g_file_system_info.partition_label);
        if (ret != ESP_OK)
        {
            ESP_LOGE(FILE_SYSTEM_TAG, "esp_spiffs_check failed");
        }
    }
    return ret;
}

bool file_system_file_exists(const char* file)
{
    if (g_file_system_info.inited)
    {
        struct stat st;
        return stat(file, &st) == 0 ? true : false;
    }
    return false;
}

int file_system_file_read(const char* file, char* buffer, int* buffer_len)
{
    FILE* f = fopen(file, "r");
    if (f == NULL)
    {
        ESP_LOGE(FILE_SYSTEM_TAG, "Cannot open file: %s", file);
        return -1;
    }
    fgets(buffer, *buffer_len, f);
    *buffer_len = strlen(buffer);
    fclose(f);
    return ESP_OK;
}

int file_system_file_write(const char* file, char* buffer, int buffer_len)
{
    FILE* f = fopen(file, "w");
    if (f == NULL)
    {
        ESP_LOGE(FILE_SYSTEM_TAG, "Cannot open file: %s", file);
        return -1;
    }
    fprintf(f, buffer, buffer_len);
    fclose(f);
    return ESP_OK;
}
