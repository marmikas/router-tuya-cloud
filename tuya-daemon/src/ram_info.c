#include "include/ram_info.h"

#include <libubus.h>
#include <libubox/blobmsg_json.h>

#include <tuya/cJSON.h>
#include <syslog.h>

struct system_info_data
{
    ram_t total_ram;
    ram_t free_ram;
    unsigned long uptime;
};

static void system_info_cb(struct ubus_request *req, int type, struct blob_attr *msg)
{
    (void)type;

    struct system_info_data *data = req->priv;

    if (msg == NULL)
    {
        syslog(LOG_ERR, "ubus system.info returned no data.");
        return;
    }

    char *json_string = blobmsg_format_json(msg, true);

    if (json_string == NULL)
    {
        syslog(LOG_ERR, "Failed to convert system.info response to JSON.");
        return;
    }

    cJSON *root = cJSON_Parse(json_string);

    free(json_string);

    if (root == NULL)
    {
        syslog(LOG_ERR, "Failed to parse system.info response.");
        return;
    }

    cJSON *memory = cJSON_GetObjectItem(root, "memory");
    cJSON *total = cJSON_GetObjectItem(memory, "total");
    cJSON *free_memory = cJSON_GetObjectItem(memory, "free");
    cJSON *uptime = cJSON_GetObjectItem(root, "uptime");

    if (!cJSON_IsNumber(total) || !cJSON_IsNumber(free_memory) || !cJSON_IsNumber(uptime))
    {
        syslog(LOG_ERR, "Invalid system.info response.");
        cJSON_Delete(root);
        return;
    }

    data->total_ram = (ram_t)(total->valuedouble / (1024ULL * 1024ULL));

    data->free_ram = (ram_t)(free_memory->valuedouble / (1024ULL * 1024ULL));

    data->uptime = (unsigned long)uptime->valuedouble;

    syslog(LOG_INFO, "System info: RAM total=%llu MB, free=%llu MB, uptime=%lu s", data->total_ram, data->free_ram, data->uptime);

    cJSON_Delete(root);
}

void get_ram_info(struct ubus_context *ctx, ram_t *ram, ram_t *free_ram, unsigned long *uptime)
{
    uint32_t object_id;
    struct system_info_data data = {0};

    int ret = ubus_lookup_id(ctx, "system", &object_id);

    if (ret != 0)
    {
        syslog(LOG_ERR, "Failed to find ubus object 'system': %s", ubus_strerror(ret));
        return;
    }

    ret = ubus_invoke(ctx, object_id, "info", NULL, system_info_cb, &data, 3000);

    if (ret != 0)
    {
        syslog(LOG_ERR, "Failed to invoke system.info: %s", ubus_strerror(ret));
        return;
    }

    *ram = data.total_ram;
    *free_ram = data.free_ram;
    *uptime = data.uptime;
}