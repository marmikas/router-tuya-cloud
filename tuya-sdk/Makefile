include $(TOPDIR)/rules.mk

PKG_NAME:=tuya-sdk
PKG_RELEASE:=1

PKG_SOURCE_PROTO:=git
PKG_SOURCE_URL:=https://github.com/tuya/tuya-iot-core-sdk.git
PKG_SOURCE_VERSION:=0208badefb2003d30e70b5b875395e3187c850d9

PKG_BUILD_DIR:=$(BUILD_DIR)/$(PKG_NAME)-$(PKG_VERSION)

CMAKE_BINARY_SUBDIR:=build

include $(INCLUDE_DIR)/package.mk
include $(INCLUDE_DIR)/cmake.mk

define Package/tuya-sdk
  SECTION:=libs
  CATEGORY:=Libraries
  TITLE:=Tuya IoT Core SDK
  URL:=https://github.com/tuya/tuya-iot-core-sdk
endef

define Package/tuya-sdk/description
  Tuya IoT Core SDK
endef

define Build/Install
endef

define Build/InstallDev
	$(INSTALL_DIR) $(1)/usr/include/tuya
	$(CP) $(PKG_BUILD_DIR)/include/*.h $(1)/usr/include/tuya/
	$(CP) $(PKG_BUILD_DIR)/interface/*.h $(1)/usr/include/tuya/
	$(CP) $(PKG_BUILD_DIR)/utils/*.h $(1)/usr/include/tuya/

	$(INSTALL_DIR) $(1)/usr/lib
	$(CP) $(PKG_BUILD_DIR)/build/lib/*.so* $(1)/usr/lib/
endef

define Package/tuya-sdk/install
	$(INSTALL_DIR) $(1)/usr/lib
	$(CP) $(PKG_BUILD_DIR)/build/lib/*.so* $(1)/usr/lib/
endef

$(eval $(call BuildPackage,tuya-sdk))