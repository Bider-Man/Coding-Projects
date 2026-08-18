// Import Modules
#include "core/ipc_client.hpp"
#include "modules/cheatsheet/keybinds.hpp"
#include <iostream>
#include <memory>
#include <string>

// Main Config
int main(int argc, char* argv[]) {
    // Check for --show-cheatsheet
    bool showCheatsheet = false;
    for (int i = 1; i < argc; ++i) {
        if (std::string(argv[i]) == "--show-cheatsheet") {
            showCheatsheet = true;
            break;
        }
    }

    if (!showCheatsheet) {
        // In the future, this would start the main event loop (e.g., for a persistent daemon)
        std::cerr << "Usage: " << argv[0] << " --show-cheatsheet\n";
        return 1;
    }

    try {
        auto ipc = std::make_shared<HyprlandIPC>();
        KeybindsWidget widget(ipc);
        widget.update();
        widget.render();
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}
