#include "DigitalIO.h"

int digital_io_init(DIGITAL_IO io)
{
    int ret = gpio_set_direction(io.pin, io.mode);
    if (ret != ESP_OK)
    {
        printf("[DigitalIO] Error initializing PIN %d\n", io.pin);
    }
    return ret;
}

int digital_io_write(DIGITAL_IO io, int state)
{
    int ret = gpio_set_level(io.pin, state);
    printf("[DigitalIO] Writing PIN %d (state=%d)\n", io.pin, state);
    if (ret != ESP_OK)
    {
        printf("[DigitalIO] Error writing PIN %d (state=%d)\n", io.pin, state);
    }
    return ret;
}

int digital_io_read(DIGITAL_IO io)
{
    return gpio_get_level(io.pin);
}