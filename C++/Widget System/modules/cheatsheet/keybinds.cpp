// Import Modules
#include "keybinds.hpp"
#include <iostream>
#include <iomanip>

// Main Config
KeybindsWidget::KeybindsWidget(std::shared_ptr<HyprlandIPC> ipc)
    : ipc_(ipc) {}

void KeybindsWidget::update() {
    try {
        auto json = ipc_->getKeybinds();
        bindings_.clear();
        for (const auto& item : json) {
            Keybinding kb;
            kb.modmask = item.value("modmask_str", "?");
            kb.key = item.value("keysym", "?");
            kb.description = item.value("description", "");
            kb.command = item.value("command", "");
            bindings_.push_back(kb);
        }
    } catch (const std::exception& e) {
        std::cerr << "Error updating keybinds: " << e.what() << std::endl;
        bindings_.clear();
    }
}

void KeybindsWidget::render() {
    if (bindings_.empty()) {
        std::cout << "No keybindings found or error occurred.\n";
        return;
    }

    // Print a nice table
    std::cout << "\n==================== Keybinds ====================\n";
    for (const auto& kb : bindings_) {
        std::cout << std::left << std::setw(20) << (kb.modmask + " + " + kb.key)
                  << std::setw(30) << kb.description
                  << "  " << kb.command << "\n";
    }
    std::cout << "=================================================\n";
}
