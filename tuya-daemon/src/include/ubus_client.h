#ifndef UBUS_CLIENT_H
#define UBUS_CLIENT_H

#include <libubus.h>

struct ubus_context *ubus_client_connect(void);
void ubus_client_disconnect(struct ubus_context *ctx);

#endif
