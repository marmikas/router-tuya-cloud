
TARGET := tuya-daemon
SOURCES := $(wildcard *.c)
INCLUDES := -Iinclude -I$(STAGING_DIR)/usr/include/tuya -I$(STAGING_DIR)/usr/include/
LIB_DIR := -L$(STAGING_DIR)/usr/lib


LIBS := \
	-llink_core \
	-lutils_modules \
	-lmiddleware_implementation \
	-lplatform_port \
	-lubus \
	-lblobmsg_json \
	-lubox \
	-largp \
	-lm

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(SOURCES)
	$(CC) $(CFLAGS) $(SOURCES) $(LDFLAGS) $(LIB_DIR) $(LIBS) -o $@

clean:
	rm -f $(TARGET)
