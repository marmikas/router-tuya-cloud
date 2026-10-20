include $(TOPDIR)/rules.mk

PKG_SRC_DIR:=$(TOPDIR)/package/tuya-daemon/src
PKG_BUILD_DEPENDS:=argp-standalone
PKG_NAME:=tuya-daemon
PKG_VERSION:=1.0
PKG_RELEASE:=1

PKG_BUILD_DIR:=$(BUILD_DIR)/$(PKG_NAME)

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

define Build/Compile
	$(MAKE) -C $(PKG_SRC_DIR) \
		CC="$(TARGET_CC)" \
		CFLAGS="$(TARGET_CFLAGS) -I$(PKG_SRC_DIR)/include -I$(STAGING_DIR)/usr/include/tuya -Og -ggdb3" \
		LDFLAGS="-L$(STAGING_DIR)/usr/lib" \
		STAGING_DIR="$(STAGING_DIR)"
endef

define Package/tuya-daemon/install
	$(INSTALL_DIR) $(1)/usr/bin
	$(INSTALL_BIN) $(PKG_SRC_DIR)/tuya-daemon $(1)/usr/bin/tuya-daemon

	$(INSTALL_DIR) $(1)/etc/init.d
	$(INSTALL_BIN) ./files/etc/init.d/tuya-daemon $(1)/etc/init.d/tuya-daemon

	$(INSTALL_DIR) $(1)/etc/config
	$(INSTALL_CONF) ./files/etc/config/tuya-daemon $(1)/etc/config/tuya-daemon
endef

$(eval $(call BuildPackage,tuya-daemon))
