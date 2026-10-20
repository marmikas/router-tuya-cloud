#ifndef RAM_INFO_H
#define RAM_INFO_H

#include <libubus.h>

typedef unsigned long long ram_t;

void get_ram_info(struct ubus_context *ctx, ram_t *ram, ram_t *free_ram, unsigned long *uptime);
#endif
