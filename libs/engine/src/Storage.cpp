#include "engine/Storage.h"

#include "Platform.h"

namespace engine
{
    bool saveText(const std::string& name, const std::string& text)
    {
        return platform::saveText(name, text);
    }

    std::string loadText(const std::string& name)
    {
        return platform::loadText(name);
    }

    void removeText(const std::string& name)
    {
        platform::removeText(name);
    }
}
