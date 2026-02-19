#include "NVM.h"

static nvs_handle_t g_nvs_handle;

static int nvm_open(void)
{
    int ret = nvs_open("storage", NVS_READWRITE, &g_nvs_handle);
    if (ret != ESP_OK)
    {
        ESP_LOGE(NVM_TAG, "nvs_open failed");
    }
    return ret;
}

static int nvm_close(void)
{
    nvs_close(g_nvs_handle);
    // TODO: add checking here?
    return ESP_OK;
}

int nvm_init(void)
{
    int ret = nvs_flash_init();
    if (ret == ESP_ERR_NVS_NO_FREE_PAGES || ret == ESP_ERR_NVS_NEW_VERSION_FOUND)
    {
        ESP_LOGI(NVM_TAG, "nvm_init erasing flash since no free pages or new version");
        if (nvs_flash_erase() != ESP_OK)
        {
            ESP_LOGE(NVM_TAG, "nvs_flash_erase failed");
        }
        ret = nvs_flash_init();
    }

    if (ret != ESP_OK)
    {
        ESP_LOGE(NVM_TAG, "nvs_flash_init failed");
        return ret;
    }
    return ret;
}

int nvm_erase(void)
{
    int ret = nvs_flash_erase();
    if (ret != ESP_OK)
    {
        ESP_LOGE(NVM_TAG, "nvs_flash_erase failed");
    }
    return ret;
}

int nvm_write_str(const char* key, const char* value, size_t length)
{
    return ESP_OK;
}

int nvm_read_str(const char* key, char* buffer, size_t length)
{
    int ret = nvm_open();
    if (ret != ESP_OK)
    {
        goto END;
    }
    
    ret = nvs_get_str(g_nvs_handle, key, buffer, &length);
    if (ret != ESP_OK)
    {
        ESP_LOGE(NVM_TAG, "nvs_get_str failed (%s)", key);
    }
END:
    nvm_close();
    return ret;
}