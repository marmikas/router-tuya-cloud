local ConfigService = require("api/ConfigService")

local Service = ConfigService:new({})

local ConfigSection = Service:section("tuya-daemon", "tuya")

local enabled = ConfigSection:option("enabled")
enabled.is_bool = true


ConfigSection:option("device_id")
ConfigSection:option("device_secret")
ConfigSection:option("product_id")

return Service