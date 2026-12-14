#include "core/Config.h"

#include <utility>

#include <yaml-cpp/yaml.h>

#include "core/Assert.h"

namespace core
{
    namespace
    {
        constexpr std::size_t MAX_ENTRIES = 10000; // Far more than any settings file, and a limit on one that loops
    }

    bool Config::readFile(const std::string& path, std::string& error)
    {
        std::vector<std::pair<std::string, YAML::Node>> sections; // Still to read
        try
        {
            sections.emplace_back("", YAML::LoadFile(path));
        }
        catch (const YAML::Exception& exception)
        {
            error = exception.what();
            return false;
        }

        for (std::size_t i = 0; i < sections.size() && i < MAX_ENTRIES; i++)
        {
            const std::string prefix = sections[i].first;
            const YAML::Node section = sections[i].second;
            CORE_ASSERT(section.IsMap() || i == 0);
            for (YAML::const_iterator it = section.begin(); section.IsMap() && it != section.end(); ++it)
            {
                if (!it->first.IsScalar())
                {
                    continue;
                }
                if (!CORE_ASSERT(mEntries.size() < MAX_ENTRIES))
                {
                    error = "too many settings";
                    return false;
                }
                const std::string key = prefix + it->first.Scalar();
                mEntries.push_back({ key, it->second.IsScalar() ? it->second.Scalar() : "", it->second.IsScalar() });
                if (it->second.IsMap())
                {
                    sections.emplace_back(key + ".", it->second);
                }
            }
        }
        return true;
    }

    template<class T>
    T Config::get(const std::string& key, const T& fallback) const
    {
        const std::string* pText = find(key);
        T value{};
        return pText != nullptr && YAML::convert<T>::decode(YAML::Node(*pText), value) ? value : fallback;
    }

    template bool Config::get(const std::string&, const bool&) const;
    template int Config::get(const std::string&, const int&) const;
    template unsigned int Config::get(const std::string&, const unsigned int&) const;
    template float Config::get(const std::string&, const float&) const;
    template double Config::get(const std::string&, const double&) const;
    template std::string Config::get(const std::string&, const std::string&) const;
}
