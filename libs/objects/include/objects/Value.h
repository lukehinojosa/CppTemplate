#pragma once

#include <string>

#include "Component.h"

namespace objects
{
    // A value that's only a value, such as the best score, so nothing has to be written to have one. It's published by its name,
    // and anything can change it with getWorld().setValue().
    class Value : public Component
    {
    public:
        static constexpr const char* TYPE = "Value";
        static constexpr const char* HELP = "Something with a name that anything can show or change";

        enum class Kind
        {
            NUMBER,
            TEXT,
            FLAG
        };

        std::string name; // Such as "best_score"
        Kind kind = Kind::NUMBER;
        double number = 0.0;
        std::string text;
        bool isYes = false;
        double full = 0.0; // For bars
        bool isSaved = false;

        void visit(Properties& values) override;
        void publish(NamedValues& values) override;
        void connect(Events& events) override;
        void onChanged() override;
    };
}
