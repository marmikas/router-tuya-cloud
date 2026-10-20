#include "include/ubus_client.h"

#include <syslog.h>

struct ubus_context *ubus_client_connect(void)
{
    struct ubus_context *ctx;

    ctx = ubus_connect(NULL);

    if (ctx == NULL)
    {
        syslog(LOG_ERR, "Failed to connect to ubus.");
        return NULL;
    }

    syslog(LOG_INFO, "Connected to ubus.");

    return ctx;
}

void ubus_client_disconnect(struct ubus_context *ctx)
{
    if (ctx == NULL)
    {
        return;
    }

    ubus_free(ctx);

    syslog(LOG_INFO, "Disconnected from ubus.");
}
