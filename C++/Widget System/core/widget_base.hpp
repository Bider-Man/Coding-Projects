// Import Modules
#pragma once

// Main Config
class WidgetBase {
    public:
        virtual ~WidgetBase() = default;
        virtual void update() = 0; // Refresh Data From The Sources
        virtual void render() = 0; // Output To Screen/Terminal
};
