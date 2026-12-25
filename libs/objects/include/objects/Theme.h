#pragma once

#include <string>

#include <ui/Theme.h>

#include "Component.h"

namespace objects
{
    // How every Canvas in its scene looks, or in all of them when it's in the Global one. Without any they're plain glass.
    class Theme : public Component
    {
    public:
        static constexpr const char* TYPE = "Theme";

        std::string file; // In the config folder, such as "theme.yaml", or empty for only the base
        ui::Base base = ui::Base::GLASS;
        bool isStill = false;

        void visit(Properties& values) override;
        void onChanged() override { mIsRead = false; }

        // Read as soon as there's a window, and again when the file is edited
        ui::Theme& getKit();

    private:
        ui::Theme mKit;
        bool mIsRead = false;
        const engine::Translations* mpWords = nullptr;
    };
}
