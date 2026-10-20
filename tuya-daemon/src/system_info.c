#include "include/system_info.h"

static int add_object(cJSON *parent, const char *name, double value)
{
    cJSON *obj = cJSON_CreateObject();

    if (obj == NULL)
        return 0;

    if (!cJSON_AddNumberToObject(obj, "value", value))
    {
        cJSON_Delete(obj);
        return 0;
    }

    cJSON_AddItemToObject(parent, name, obj);
    return 1;
}

char *system_info_to_json(ram_t ram_total, ram_t ram_free, double cpu_usage, unsigned long uptime, const network_info *network)
{
    cJSON *root = cJSON_CreateObject();

    if (root == NULL)
        return NULL;

    if (!add_object(root, "ram_total", (double)ram_total) || !add_object(root, "ram_free", (double)ram_free) || !add_object(root, "uptime", (double)uptime) || !add_object(root, "cpu_usage", cpu_usage))
    {
        cJSON_Delete(root);
        return NULL;
    }

    cJSON *interfaces = network_info_to_json(network);

    if (interfaces == NULL)
    {
        cJSON_Delete(root);
        return NULL;
    }

    cJSON *interfaces_property = cJSON_CreateObject();

    if (interfaces_property == NULL)
    {
        cJSON_Delete(interfaces);
        cJSON_Delete(root);
        return NULL;
    }

    cJSON_AddItemToObject(interfaces_property, "value", interfaces);
    cJSON_AddItemToObject(root, "interfaces", interfaces_property);

    char *json = cJSON_PrintUnformatted(root);
    cJSON_Delete(root);

    return json;
}
