#include "engine/Storage.h"

#ifdef __EMSCRIPTEN__
#include <cstdlib>

#include <emscripten/em_js.h>

// Named by the page's folder, since every game on one host shares the same storage
EM_JS(char*, jsLoadText, (const char* pName), {
    var text = "";
    try {
        text = window.localStorage.getItem(location.pathname.slice(0, location.pathname.lastIndexOf("/") + 1) + UTF8ToString(pName)) || "";
    } catch (e) {
    }
    return stringToNewUTF8(text);
});

EM_JS(int, jsSaveText, (const char* pName, const char* pText), {
    try {
        window.localStorage.setItem(location.pathname.slice(0, location.pathname.lastIndexOf("/") + 1) + UTF8ToString(pName), UTF8ToString(pText));
    } catch (e) {
        return 0;
    }
    return 1;
});

EM_JS(void, jsRemoveText, (const char* pName), {
    try {
        window.localStorage.removeItem(location.pathname.slice(0, location.pathname.lastIndexOf("/") + 1) + UTF8ToString(pName));
    } catch (e) {
    }
});
EM_JS_DEPS(engineStorage, "$UTF8ToString,$stringToNewUTF8");
#else
#include <cstdio>
#include <fstream>
#include <sstream>

#include <raylib.h>
#endif

namespace engine
{
#ifdef __EMSCRIPTEN__
    bool saveText(const std::string& name, const std::string& text)
    {
        return jsSaveText(name.c_str(), text.c_str()) != 0;
    }

    std::string loadText(const std::string& name)
    {
        char* pText = jsLoadText(name.c_str());
        std::string text = pText != nullptr ? pText : "";
        std::free(pText);
        return text;
    }

    void removeText(const std::string& name)
    {
        jsRemoveText(name.c_str());
    }
#else
    namespace
    {
        std::string pathFor(const std::string& name)
        {
            return std::string(GetApplicationDirectory()) + name;
        }
    }

    bool saveText(const std::string& name, const std::string& text)
    {
        std::ofstream file(pathFor(name), std::ios::binary);
        file << text;
        file.close();
        return !file.fail();
    }

    std::string loadText(const std::string& name)
    {
        std::ifstream file(pathFor(name), std::ios::binary);
        std::stringstream text;
        text << file.rdbuf();
        return text.str();
    }

    void removeText(const std::string& name)
    {
        std::remove(pathFor(name).c_str());
    }
#endif
}
