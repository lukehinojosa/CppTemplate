#include <doctest/doctest.h>

#include <cstdio>
#include <cstdlib>
#include <string>

#include <core/Platform.h>
#include <engine/Storage.h>

namespace
{
    // What card_checks.cpp has to say, or nothing where there's no card that can follow rays
    std::string checkCard()
    {
        const std::string file = "card_checks.txt";
        (void)std::remove(file.c_str());
        const std::string command = std::string("\"") + CARD_CHECKS + "\" " + file;
        // Windows takes off the first and last quotes
        const int answer = std::system((core::IS_WINDOWS ? "\"" + command + "\" > NUL 2>&1" : command + " > /dev/null 2>&1").c_str());
        const std::string text = engine::readText(file);
        CHECK((text.empty() || answer == 0));
        (void)std::remove(file.c_str());
        return text;
    }
}

TEST_CASE("shaders that compute and shaders that draw meet the same things with rays")
{
    const std::string text = checkCard();
    if (text.empty())
    {
        MESSAGE("There's no graphics card here that can follow rays, so that wasn't checked");
        return;
    }
    INFO(text);
    CHECK(text.find("failed") == std::string::npos);
    CHECK(text.ends_with("finished\n"));
}
