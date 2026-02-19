#include <stdio.h>
#include "Modules.h"

static MODULE* g_modules[MAX_NUM_MODULES] = { NULL };
static uint8_t g_num_modules = 0;

static QueueHandle_t g_modules_queue_ptr = NULL;

static void modules_process(void* arg)
{
    while (true)
    {
        MODULE_MSG mod_msg;
        if (xQueueReceive(g_modules_queue_ptr, &mod_msg, (TickType_t) 10) != pdPASS)
        {
            continue;
        }

        for (int i = 0; i < g_num_modules; ++i)
        {
            // TODO: handle broadcast messages
            if (g_modules[i]->id == mod_msg.id)
            {
                if (g_modules[i]->handle != NULL)
                {
                    g_modules[i]->handle(mod_msg.module_cmd, mod_msg.buffer, mod_msg.buffer_len);
                }
                break;
            }
        }
    }
}

MODULE* modules_find_module(int id)
{
    for (int i = 0; i < g_num_modules; ++i)
    {
        if (g_modules[i]->id == id)
        {
            return g_modules[i];
        }
    }
    return NULL;
}

int modules_register(MODULE* module)
{
    if (g_num_modules == MAX_NUM_MODULES)
    {
        ESP_LOGE("modules", "Maximum number of modules reached (%d)", MAX_NUM_MODULES);
        return -1;
    }    
    if (g_modules[g_num_modules] == NULL)
    {
        g_modules[g_num_modules] = module;
        g_num_modules++;
    }
    return 0;
}

void modules_start(void)
{
    for (int i = 0; i < g_num_modules; ++i)
    {
        int ret = 0;
        if (g_modules[i]->init != NULL)
        {
            ret = g_modules[i]->init();
            if (ret != 0)
            {
                printf("module %s (%d) failed to init\n", g_modules[i]->name, g_modules[i]->id);
                continue;
            }
        }

        if (g_modules[i]->start != NULL)
        {
            ret = g_modules[i]->start();
            if (ret != 0)
            {
                printf("module %s (%d) failed to start\n", g_modules[i]->name, g_modules[i]->id);
                continue;
            }
        }
    }

    g_modules_queue_ptr = xQueueCreate(10, sizeof(MODULE_MSG));
    if (g_modules_queue_ptr == NULL)
    {
        printf("modules failed to create message queue (xQueueCreate)");
    }
    else
    {
        xTaskCreatePinnedToCore(modules_process, "modules_core0", 4096, (void*) MODULE_TASK, TASK_PRIO_3, NULL, CORE0);
    }
}

void modules_send(int id, int module_cmd, uint8_t* buffer, int buffer_len)
{
    MODULE_MSG mod_msg = {
        .id = id,
        .module_cmd = module_cmd,
        .buffer_len = buffer_len
    };

    if (buffer_len != 0 && buffer != NULL)
    {
        memcpy(mod_msg.buffer, buffer, buffer_len);
    }

    if (xQueueSendToBack(g_modules_queue_ptr, &mod_msg, (TickType_t) 10) != pdPASS)
    {
        printf("modules failed to send message (xQueueSendBack)");
    }
}

void modules_load_config(void)
{
    for (int i = 0; i < g_num_modules; ++i)
    {
        if (g_modules[i]->load != NULL)
        {
            char file[2048] = {0};
            sprintf(file, "/ffs/%s.txt", g_modules[i]->name);
            if (file_system_file_exists(file))
            {
                printf("module %s (%d) loading config\n", g_modules[i]->name, g_modules[i]->id);
                char buffer[2048] = {0};
                int buffer_len = 2048;
                file_system_file_read(file, buffer, &buffer_len);
                g_modules[i]->load(buffer, buffer_len);
            }
        }
    }
}

void modules_save_config(int id, char* buffer, int buffer_len)
{
    MODULE* module = modules_find_module(id);
    if (module != NULL)
    {
        char file[2048] = {0};
        sprintf(file, "/ffs/%s.txt", module->name);
        printf("module %s (%d) saving config\n", module->name, module->id);
        file_system_file_write(file, buffer, buffer_len);
    }
}

void modules_register_debug_cmds(void)
{
    for (int i = 0; i < g_num_modules; ++i)
    {
        if (g_modules[i]->debug != NULL)
        {
            console_register_cmd(g_modules[i]->name, "", "", g_modules[i]->debug);
        }
    }
}