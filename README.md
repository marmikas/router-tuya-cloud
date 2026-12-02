# Router Tuya Cloud — Project Explanation

## Purpose

This project adapts https://github.com/marmikas/tuya-daemon-task for OpenWrt / Teltonika RUTOS.

Unlike the previous Linux daemon, this version uses ubus to retrieve router information.

## Application flow

1. `main.c` registers SIGINT/SIGTERM handlers, initializes syslog, and parses the Tuya credentials.
2. `tuya_client.c` initializes the MQTT client and connects to `m1.tuyacn.com:8883` using the bundled CA certificate.
3. `ubus_client.c` connects to the router's ubus system bus.
4. The main loop collects RAM and uptime through ubus, CPU usage through `/proc/stat`, and network details through ubus.
5. `system_info.c` creates a JSON payload, which `tuya_client.c` reports to Tuya Cloud.
6. The loop sleeps for 10 seconds and repeats. On SIGINT or SIGTERM, it closes the ubus and Tuya connections.

## Main source files

| File | Purpose |
|---|---|
| `main.c` | Initializes and coordinates the application. |
| `cpu_info.c` | Calculates CPU usage from two `/proc/stat` readings, one second apart. |
| `ram_info.c` | Calls ubus `system.info` to obtain total RAM, free RAM, and uptime. RAM is converted from bytes to MiB. |
| `network_info.c` | Calls `network.interface dump` to enumerate interfaces, then `network.device status` to read RX/TX byte counters. Skips `lo` and interfaces without IPv4 addresses. |
| `system_info.c` | Builds the telemetry JSON with cJSON. |
| `tuya_client.c` | Configures MQTT/TLS, handles connection and message callbacks, and processes the `write_to_log` action. |
| `ubus_client.c` | Connects to and disconnects from ubus. |
| `opt_conf.c` | Parses `-i` (device ID), `-s` (device secret), `-p` (product ID), and optional `-d` (daemon mode). |
| `daemon.c` | Implements basic daemonization using `fork()` and `setsid()`. |

How ubus is used: `ram_info.c` invokes the `system.info` method. `network_info.c` invokes `network.interface dump`, then requests `network.device status` for each suitable interface. CPU usage is read directly from `/proc/stat`, not ubus.

## OpenWrt integration

The repository contains three package areas:

- **`tuya-daemon/`** defines the OpenWrt daemon package and installs the executable, init script, and UCI configuration. It depends on `tuya-sdk`, `libubus`, `libubox`, and `libblobmsg-json`.
- **`tuya-sdk/`** fetches a pinned Tuya IoT Core SDK revision and builds it with CMake. Its patch changes SDK libraries from static to shared, sets an `$ORIGIN` path, and disables building examples.
- **`vuci-app-tuya-daemon-api/`** exposes the settings through a VuCI API service. It defines `enabled`, `device_id`, `device_secret`, and `product_id`.

### UCI and procd

The default UCI file is `tuya-daemon/files/etc/config/tuya-daemon` and the daemon is disabled by default (`enabled '0'`). 
The init script reads the configuration and, when enabled and all credentials are present, asks procd to start `/usr/bin/tuya-daemon` with the credential arguments.

## Build files

- `tuya-daemon/src/Makefile` compiles the C sources and links the Tuya SDK shared libraries and OpenWrt libraries (`ubus`, `blobmsg_json`, and `ubox`), plus `argp` and `libm`.
- `tuya-daemon/Makefile` defines package metadata, dependencies, and installation locations.
- `tuya-sdk/Makefile` obtains and builds the Tuya SDK as an OpenWrt package.

The project is intended to be built inside an OpenWrt build environment with the target toolchain and dependencies available.
