include $(TOPDIR)/rules.mk

PKG_NAME:=Blynk_daemon
PKG_RELEASE:=1
PKG_VERSION:=1.0.0

include $(INCLUDE_DIR)/package.mk
include $(INCLUDE_DIR)/cmake.mk

define Package/Blynk_daemon
	CATEGORY:=Base system
	TITLE:=Blynk daemon
	DEPENDS:=+libmosquitto +glib2
endef

define Package/Blynk_daemon/description
	A daemon program that connects to Blynk IoT cloud
endef

define Package/Blynk_daemon/install
	$(INSTALL_DIR) $(1)/usr/bin
	$(INSTALL_BIN) $(PKG_BUILD_DIR)/blynkd $(1)/usr/bin
	$(INSTALL_DIR) $(1)/etc/config
	$(INSTALL_DIR) $(1)/etc/init.d
	$(INSTALL_BIN) ./files/blynkd.init $(1)/etc/init.d/blynkd
	$(INSTALL_CONF) ./files/blynkd.config $(1)/etc/config/blynkd
endef

$(eval $(call BuildPackage,Blynk_daemon))

