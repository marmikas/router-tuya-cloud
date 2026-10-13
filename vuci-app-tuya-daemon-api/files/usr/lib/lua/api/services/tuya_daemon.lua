local FunctionService = require("api/FunctionService")

local TuyaDaemon = FunctionService:new()


function TuyaDaemon:RestartAction()
    local result = os.execute("/etc/init.d/tuya-daemon restart >/dev/null 2>&1")

    if result ~= 0 then
        return self:ResponseError("Failed to restart tuya-daemon")
    end

    return self:ResponseOK({
        result = "tuya-daemon restarted"
    })
end


function TuyaDaemon:StartAction()
    local result = os.execute("/etc/init.d/tuya-daemon start >/dev/null 2>&1")

    if result ~= 0 then
        return self:ResponseError("Failed to start tuya-daemon")
    end

    return self:ResponseOK({
        result = "tuya-daemon started"
    })
end

function TuyaDaemon:StopAction()
    local result = os.execute("/etc/init.d/tuya-daemon stop >/dev/null 2>&1")

    if result ~= 0 then
        return self:ResponseError("Failed to stop tuya-daemon")
    end

    return self:ResponseOK({
        result = "tuya-daemon stopped"
    })
end


function TuyaDaemon:StatusAction()
    local handle = io.popen("/etc/init.d/tuya-daemon status 2>&1")
    local output = handle:read("*a")
    handle:close()

    return self:ResponseOK({
        result = output
    })
end


local restart_action = TuyaDaemon:action("restart", TuyaDaemon.RestartAction)
local start_action = TuyaDaemon:action("start", TuyaDaemon.StartAction)
local stop_action = TuyaDaemon:action("stop", TuyaDaemon.StopAction)
local status_action = TuyaDaemon:action("status", TuyaDaemon.StatusAction)

return TuyaDaemon