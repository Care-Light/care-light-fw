#include "UUID.h"

void get_uuid(UUID uuid)
{
    char readUUID[] = "0001";
    memcpy(uuid, readUUID, UUID_LEN);
}

void get_device_id(DEVID devid)
{
    UUID uuid = {0};
    get_uuid(uuid);
    sprintf(devid, "%s_%s", DEV_NAME, uuid);
}
