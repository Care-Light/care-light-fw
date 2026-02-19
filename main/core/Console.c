#include "Console.h"

static esp_console_repl_t* repl = NULL;

int console_register_cmd(const char* command, const char* help, const char* hint, int (*func) (int, char**))
{
    const esp_console_cmd_t esp_cmd = {
        .command = command,
        .help = help,
        .hint = hint,
        .func = func
    };
    int ret = esp_console_cmd_register(&esp_cmd);
    if (ret != ESP_OK)
    {
        ESP_LOGE(CONSOLE_TAG, "esp_console_cmd_register failed to register command: %s", command);
    }
    return ret;
}

int console_init(void)
{
    esp_console_repl_config_t repl_config = ESP_CONSOLE_REPL_CONFIG_DEFAULT();
    repl_config.prompt = ">";
    repl_config.max_cmdline_length = 1024;

    esp_console_dev_uart_config_t uart_config = ESP_CONSOLE_DEV_UART_CONFIG_DEFAULT();
    int ret = esp_console_new_repl_uart(&uart_config, &repl_config, &repl);
    if (ret != ESP_OK)
    {
        ESP_LOGE(CONSOLE_TAG, "esp_console_new_repl_uart failed");
        return ret;
    }
    esp_console_register_help_command();
    return ret;
}

int console_start(void)
{
    ESP_LOGI(CONSOLE_TAG, "starting console");
    int ret = esp_console_start_repl(repl);
    if (ret != ESP_OK)
    {
        ESP_LOGE(CONSOLE_TAG, "esp_console_start_repl failed");
    }
    return ret;
}