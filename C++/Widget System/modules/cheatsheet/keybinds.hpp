// Import Modules
#pragma once
#include "core/widget_base.hpp"
#include "core/ipc_client.hpp"
#include <memory>
#include <vector>
#include <string>

// Main Config
    
struct Keybinding {
    std::string modmask;
    std::string key;
    std::string description;
    std::string command;
};

class KeybindsWidget : public WidgetBase {
    public:
        explicit KeybindsWidget(std::shared_ptr<HyprlandIPC> ipc);
        void update() override;
        void render() override;;

    private:
        std::shared_ptr<HyprlandIPC> ipc_;
        std::vector<Keybinding> bindings_;
};
