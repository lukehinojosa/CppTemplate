#pragma once

#include <string_view>

namespace engine
{
    // The form of a word a language uses for a whole number of things: "zero", "one", "two", "few", "many" or "other"
    const char* getPluralForm(std::string_view language, long long number);
}
