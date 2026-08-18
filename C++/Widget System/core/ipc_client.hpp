#pragma once
#include <string>
#include <nlohmann/json.hpp>

class HyprlandIPC {
public:
    HyprlandIPC();
    std::string sendCommand(const std::string& cmd);
    nlohmann::json getKeybinds();
private:
    std::string socketPath_;
};
