#include <doctest/doctest.h>

#include <cstdlib>
#include <string>

#include <core/Platform.h>
#include <engine/CrashReports.h>

namespace
{
    const std::string FOLDER = "crashes_test";

    std::string crash(const std::string& kind)
    {
        engine::removeCrashReports(FOLDER);
        const std::string command = std::string("\"") + CRASH_DUMMY + "\" " + kind;
        // Windows takes off the first and last quotes
        const int answer = std::system(((core::IS_WINDOWS ? "\"" + command + "\" > NUL" : command + " > /dev/null 2>&1")).c_str());
        CHECK(answer != 0);
        const std::vector<engine::CrashReport> reports = engine::findCrashReports(FOLDER);
        REQUIRE(reports.size() == 1);
        engine::removeCrashReports(FOLDER);
        CHECK(engine::findCrashReports(FOLDER).empty());
        return reports[0].text;
    }

    bool has(const std::string& text, const std::string& part)
    {
        return text.find(part) != std::string::npos;
    }
}

TEST_CASE("Crashes leave a report that says what happened")
{
    const std::string text = crash("memory");
    INFO(text);
    CHECK(has(text, "Dummy 1.2.3 stopped: it used memory"));
    CHECK(has(text, "Scene: level 4"));
    CHECK_FALSE(has(text, "Scene: title"));
    CHECK(has(text, "main")); // In the stack
    CHECK(has(text, "INFO: line 0\n")); // The first few and the last
    CHECK(has(text, "more ..."));
    CHECK_FALSE(has(text, "line 200\n"));
    CHECK(has(text, "INFO: line 499\n"));
}

TEST_CASE("So does running out of stack, or giving up")
{
    const std::string text = crash("stack");
    INFO(text);
    CHECK(has(text, "stack ran out"));
    CHECK(has(text, "INFO: line 499\n"));
    const std::string gaveUp = crash("abort");
    INFO(gaveUp);
    CHECK(has(gaveUp, "abort()"));
    CHECK(has(gaveUp, "crashOnPurpose"));
}
