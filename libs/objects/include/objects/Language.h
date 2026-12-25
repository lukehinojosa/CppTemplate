#pragma once

#include <string>
#include <vector>

#include <engine/Translations.h>

#include "Component.h"

namespace objects
{
    // The languages a game has, for every text that starts with @. The one that's chosen is published as "language" and saved,
    // so a Picker tied to that is all a menu needs. Before the player has chosen it's what their computer is set to.
    class Language : public Component
    {
    public:
        static constexpr const char* TYPE = "Language";

        std::vector<std::string> codes = { "en" }; // The first has the words the others are missing
        std::string folder = "languages"; // In the config folder, with a file for each

        void visit(Properties& values) override;
        void publish(NamedValues& values) override;
        void onStart() override;
        void onUpdate(float dt) override;
        void onChanged() override;

        const engine::Translations& getWords();

    private:
        void read();

        engine::Translations mWords;
        std::string mChosen; // Empty until there is one
        std::vector<std::string> mReadCodes;
        std::string mReadFolder;
    };
}
