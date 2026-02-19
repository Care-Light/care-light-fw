#ifndef DIGITIAL_IO_H
#define DIGITIAL_IO_H

#include "driver/gpio.h"

enum IO_States
{
    LOW = 0,
    HIGH = 1
};

typedef struct _digital_io {
    gpio_num_t pin;
    gpio_mode_t mode;
} DIGITAL_IO;

int digital_io_init(DIGITAL_IO io);
int digital_io_write(DIGITAL_IO io, int state);
int digital_io_read(DIGITAL_IO io);

#endif