#ifndef UUID_H
#define UUID_H

#include <stdio.h>
#include <string.h>

#define UUID_LEN 5

#define DEV_NAME "CareLight"
#define DEV_NAME_LEN 9 + 1 + UUID_LEN + 1

typedef char DEVID[DEV_NAME_LEN]; // CareLight_XXXX
typedef char UUID[UUID_LEN];

void get_uuid(UUID uuid);
void get_device_id(DEVID devid);

#endif
