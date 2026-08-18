#include "ipc_client.hpp"
#include <cstdio>
#include <memory>
#include <stdexcept>
#include <array>
#include <iostream>

std::string exec(const char* cmd) {
    std::array<char, 128> buffer;
    std::string result;
    std::unique_ptr<FILE, decltype(&pclose)> pipe(popen(cmd, "r"), pclose);
    if (!pipe) {
        throw std::runtime_error("popen() failed!");
    }
    while (fgets(buffer.data(), buffer.size(), pipe.get()) != nullptr) {
        result += buffer.data();
    }
    return result;
}

HyprlandIPC::HyprlandIPC() {
    // No socket path needed – we use hyprctl
}

std::string HyprlandIPC::sendCommand(const std::string& cmd) {
    // Not used – we'll use getKeybinds directly
    return "";
}

nlohmann::json HyprlandIPC::getKeybinds() {
    std::string output = exec("hyprctl binds -j");
    try {
        return nlohmann::json::parse(output);
    } catch (const nlohmann::json::parse_error& e) {
        throw std::runtime_error("Failed to parse JSON from hyprctl: " + std::string(e.what()));
    }
}
