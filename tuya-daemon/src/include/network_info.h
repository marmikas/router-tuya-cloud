#ifndef NETWORK_INFO_H
#define NETWORK_INFO_H

#include <libubus.h>
#include <netinet/in.h>
#include <stddef.h>

#include <tuya/cJSON.h>

typedef unsigned long long ull_t;

typedef struct
{
    char name[64];
    char ip_address[INET6_ADDRSTRLEN];
    int netmask;

    ull_t tx_bytes;
    ull_t rx_bytes;
} network_interface;

typedef struct
{
    network_interface *interfaces;
    size_t count;
} network_info;

void free_network_info(network_info *info);

void get_network_info(struct ubus_context *ctx, network_info *info);

cJSON *network_info_to_json(const network_info *info);

#endif