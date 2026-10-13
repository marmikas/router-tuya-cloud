include $(TOPDIR)/rules.mk

PKG_NAME:=tuya-daemon
PKG_VERSION:=1.0
PKG_RELEASE:=1

PKG_BUILD_DIR:=$(BUILD_DIR)/$(PKG_NAME)-$(PKG_VERSION)

include $(INCLUDE_DIR)/package.mk

define Package/tuya-daemon
  SECTION:=utils
  CATEGORY:=Utilities
  TITLE:=Tuya IoT daemon
  DEPENDS:=+tuya-sdk +libubus +libubox +libblobmsg-json
endef

define Package/tuya-daemon/description
  Daemon for collecting router information and reporting it to Tuya IoT Cloud.
endef

TARGET_CFLAGS += -I$(PKG_BUILD_DIR)/include
TARGET_CFLAGS += -I$(STAGING_DIR)/usr/include/tuya
TARGET_CFLAGS += -Og -ggdb3

define Build/Prepare
	mkdir -p $(PKG_BUILD_DIR)
	$(CP) ./src $(PKG_BUILD_DIR)/
	$(CP) ./include $(PKG_BUILD_DIR)/
	$(CP) ./certs $(PKG_BUILD_DIR)/
endef

define Build/Compile
	$(TARGET_CC) $(TARGET_CFLAGS) \
		-o $(PKG_BUILD_DIR)/tuya-daemon \
		$(PKG_BUILD_DIR)/src/*.c \
		-L$(STAGING_DIR)/usr/lib \
		-llink_core \
		-lutils_modules \
		-lmiddleware_implementation \
		-lplatform_port \
		-lubus \
		-lblobmsg_json \
		-lubox \
		-largp \
		-lm
endef

define Package/tuya-daemon/install
	$(INSTALL_DIR) $(1)/usr/bin
	$(INSTALL_BIN) $(PKG_BUILD_DIR)/tuya-daemon $(1)/usr/bin/tuya-daemon

	$(INSTALL_DIR) $(1)/etc/init.d
	$(INSTALL_BIN) ./files/etc/init.d/tuya-daemon $(1)/etc/init.d/tuya-daemon

	$(INSTALL_DIR) $(1)/etc/config
	$(INSTALL_CONF) ./files/etc/config/tuya-daemon $(1)/etc/config/tuya-daemon
endef

$(eval $(call BuildPackage,tuya-daemon))