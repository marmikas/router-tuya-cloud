#include "include/network_info.h"

#include <libubus.h>
#include <libubox/blobmsg_json.h>
#include <syslog.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

struct network_request
{
    struct ubus_context *ctx;
    network_info *info;
};

static void stats_cb(struct ubus_request *req, int type, struct blob_attr *msg)
{
    (void)type;

    // Retrieve interface pointer passed to ubus_invoke
    network_interface *interface = req->priv;

    if (msg == NULL)
    {
        syslog(LOG_ERR, "network.device status returned no data.");
        return;
    }

    // Convert blobmsg to JSON
    char *json = blobmsg_format_json(msg, true);
    if (json == NULL)
    {
        syslog(LOG_ERR, "Failed to convert device status to JSON.");
        return;
    }

    cJSON *root = cJSON_Parse(json);
    free(json);

    if (root == NULL)
    {
        syslog(LOG_ERR, "Failed to parse device status.");
        return;
    }

    // Locate statistic object
    cJSON *statistics = cJSON_GetObjectItem(root, "statistics");

    if (statistics != NULL)
    {
        // Get RX/TX bytes
        cJSON *rx_bytes = cJSON_GetObjectItem(statistics, "rx_bytes");
        cJSON *tx_bytes = cJSON_GetObjectItem(statistics, "tx_bytes");

        if (cJSON_IsNumber(rx_bytes))
            interface->rx_bytes = (ull_t)rx_bytes->valuedouble;

        if (cJSON_IsNumber(tx_bytes))
            interface->tx_bytes = (ull_t)tx_bytes->valuedouble;
    }

    cJSON_Delete(root);
}

static void get_device_stats(struct ubus_context *ctx, const char *device, network_interface *interface)
{
    uint32_t object_id;

    // Find device
    int ret = ubus_lookup_id(ctx, "network.device", &object_id);

    if (ret != 0)
    {
        syslog(LOG_ERR, "Failed to find network.device: %s", ubus_strerror(ret));
        return;
    }

    // Build a request message
    // Init to zero
    struct blob_buf request = {0};

    // Init for use
    blob_buf_init(&request, 0);

    // Add string field with name "name"
    blobmsg_add_string(&request, "name", device);

    // Invokes status method on object with ID object_id, pass stats_cb to process response
    ret = ubus_invoke(ctx, object_id, "status", request.head, stats_cb, interface, 3000);

    if (ret != 0)
        syslog(LOG_ERR, "Failed to get statistics for %s: %s", device, ubus_strerror(ret));

    blob_buf_free(&request);
}

static void process_interface(struct network_request *request, cJSON *interface_json)
{
    cJSON *device = cJSON_GetObjectItem(interface_json, "device");
    cJSON *ipv4 = cJSON_GetObjectItem(interface_json, "ipv4-address");

    if (!cJSON_IsString(device) || !cJSON_IsArray(ipv4) || cJSON_GetArraySize(ipv4) == 0)
        return;

    if (strcmp(device->valuestring, "lo") == 0)
        return;

    // Get the first entry
    cJSON *address = cJSON_GetArrayItem(ipv4, 0);

    // Extract IPv4 and mask
    cJSON *ip = cJSON_GetObjectItem(address, "address");
    cJSON *mask = cJSON_GetObjectItem(address, "mask");

    if (!cJSON_IsString(ip) || !cJSON_IsNumber(mask))
        return;

    network_interface *interfaces_new = realloc(request->info->interfaces, (request->info->count + 1) * sizeof(network_interface));

    if (interfaces_new == NULL)
    {
        syslog(LOG_ERR, "Failed to allocate network interface.");
        return;
    }

    // Assign after checking for allocation failure
    request->info->interfaces = interfaces_new;

    // Get new elements address
    network_interface *interface = &request->info->interfaces[request->info->count];

    // Fill with zeros (for rx/tx)
    memset(interface, 0, sizeof(*interface));

    // Copy name and IP an mask
    strncpy(interface->name, device->valuestring, sizeof(interface->name) - 1);
    strncpy(interface->ip_address, ip->valuestring, sizeof(interface->ip_address) - 1);
    interface->netmask = mask->valueint;

    // Request traffic data, pass the address of the current array element, ctx and device name
    get_device_stats(request->ctx, device->valuestring, interface);

    request->info->count++;
}

static void interface_cb(struct ubus_request *req, int type, struct blob_attr *msg)
{
    (void)type; // don't need

    // Retrieve the network request structure from get_network_info
    struct network_request *request = req->priv;

    // Check for empty response
    if (msg == NULL)
    {
        syslog(LOG_ERR, "network.interface dump returned no data.");
        return;
    }

    // Convert into json string
    char *json = blobmsg_format_json(msg, true);
    if (json == NULL)
    {
        syslog(LOG_ERR, "Failed to convert interface dump to JSON.");
        return;
    }

    // Parse
    cJSON *root = cJSON_Parse(json);
    free(json);

    if (root == NULL)
    {
        syslog(LOG_ERR, "Failed to parse interface dump.");
        return;
    }

    // Get the interface array
    cJSON *interfaces = cJSON_GetObjectItem(root, "interface");

    if (!cJSON_IsArray(interfaces))
    {

        syslog(LOG_ERR, "Interface field is not an array.");
        cJSON_Delete(root);
        return;
    }

    // Loop through each element in the array
    cJSON *interface_json;
    cJSON_ArrayForEach(interface_json, interfaces)
    {
        process_interface(request, interface_json);
    }

    cJSON_Delete(root);
}

void get_network_info(struct ubus_context *ctx, network_info *info)
{
    uint32_t object_id;

    // Initialize structure
    info->interfaces = NULL;
    info->count = 0;

    // Find the network.interface object, assign ID
    int ret = ubus_lookup_id(ctx, "network.interface", &object_id);

    if (ret != 0)
    {
        syslog(LOG_ERR, "Failed to find network.interface: %s", ubus_strerror(ret));
        return;
    }

    // Store data for callback
    struct network_request request = {
        .ctx = ctx,
        .info = info};

    // Call dump method on object with ID object_ID. interface_cb processes the data.
    // Pass request so callback can access both ctx and network info
    ret = ubus_invoke(ctx, object_id, "dump", NULL, interface_cb, &request, 3000);

    if (ret != 0)
        syslog(LOG_ERR, "Failed to invoke network.interface dump: %s", ubus_strerror(ret));
}

cJSON *network_info_to_json(const network_info *info)
{
    cJSON *interfaces = cJSON_CreateArray();

    if (interfaces == NULL)
        return NULL;

    // Iterate over collected interfaces
    for (size_t i = 0; i < info->count; i++)
    {
        const network_interface *interface = &info->interfaces[i];

        cJSON *object = cJSON_CreateObject();

        if (object == NULL)
        {
            cJSON_Delete(interfaces);
            return NULL;
        }

        cJSON_AddStringToObject(object, "name", interface->name);
        cJSON_AddStringToObject(object, "ip_address", interface->ip_address);
        cJSON_AddNumberToObject(object, "netmask", interface->netmask);
        cJSON_AddNumberToObject(object, "rx_bytes", interface->rx_bytes);
        cJSON_AddNumberToObject(object, "tx_bytes", interface->tx_bytes);

        char *json_string = cJSON_PrintUnformatted(object);

        cJSON_Delete(object);

        if (json_string == NULL)
            continue;

        cJSON_AddItemToArray(interfaces, cJSON_CreateString(json_string));

        free(json_string);
    }

    return interfaces;
}

void free_network_info(network_info *info)
{
    free(info->interfaces);
    info->interfaces = NULL;
    info->count = 0;
}