#include "core/Config.h"

// Takes ConfigYaml.cpp's place when the build has no YAML reader
namespace core
{
    bool Config::readFile(const std::string&, std::string& error)
    {
        error = "built without TEMPLATE_YAML_CONFIG";
        return false;
    }

    template<class T>
    T Config::get(const std::string&, const T& fallback) const
    {
        return fallback;
    }

    template bool Config::get(const std::string&, const bool&) const;
    template int Config::get(const std::string&, const int&) const;
    template unsigned int Config::get(const std::string&, const unsigned int&) const;
    template float Config::get(const std::string&, const float&) const;
    template double Config::get(const std::string&, const double&) const;
    template std::string Config::get(const std::string&, const std::string&) const;
}
