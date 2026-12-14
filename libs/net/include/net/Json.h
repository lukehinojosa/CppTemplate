#pragma once

#include <cstdint>
#include <string>
#include <nlohmann/json.hpp>

#include "core/Assert.h"

// Reading JSON that came over the network. A field that's missing or the wrong type gives the fallback, where the
// library's own functions would throw.
namespace net
{
    // Not an object when the text isn't one
    [[nodiscard]] inline nlohmann::json parseMessage(const std::string& text)
    {
        return nlohmann::json::parse(text, nullptr, false);
    }

    // Text that isn't valid UTF-8 is replaced
    [[nodiscard]] inline std::string writeMessage(const nlohmann::json& message)
    {
        CORE_ASSERT(message.is_object());
        return message.dump(-1, ' ', false, nlohmann::json::error_handler_t::replace);
    }

    [[nodiscard]] inline std::string readText(const nlohmann::json& message, const char* pKey, const std::string& fallback = "")
    {
        CORE_ASSERT(pKey != nullptr);
        if (!message.is_object())
        {
            return fallback;
        }
        const nlohmann::json::const_iterator it = message.find(pKey);
        return it != message.end() && it->is_string() ? it->get<std::string>() : fallback;
    }

    [[nodiscard]] inline std::int64_t readNumber(const nlohmann::json& message, const char* pKey, std::int64_t fallback = 0)
    {
        CORE_ASSERT(pKey != nullptr);
        if (!message.is_object())
        {
            return fallback;
        }
        const nlohmann::json::const_iterator it = message.find(pKey);
        return it != message.end() && it->is_number_integer() ? it->get<std::int64_t>() : fallback;
    }

    // True only for a field that's there and true
    [[nodiscard]] inline bool readFlag(const nlohmann::json& message, const char* pKey)
    {
        CORE_ASSERT(pKey != nullptr);
        if (!message.is_object())
        {
            return false;
        }
        const nlohmann::json::const_iterator it = message.find(pKey);
        return it != message.end() && it->is_boolean() && it->get<bool>();
    }

    // The list under a key, empty when there isn't one
    [[nodiscard]] inline const nlohmann::json& readList(const nlohmann::json& message, const char* pKey)
    {
        static const nlohmann::json NOTHING = nlohmann::json::array();
        CORE_ASSERT(pKey != nullptr);
        if (!message.is_object())
        {
            return NOTHING;
        }
        const nlohmann::json::const_iterator it = message.find(pKey);
        return it != message.end() && it->is_array() ? *it : NOTHING;
    }
}
