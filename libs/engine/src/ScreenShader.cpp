#include "engine/ScreenShader.h"

#include "shaders/picture.vert.h"

#include <algorithm>
#include <cctype>

#include "core/Assert.h"
#include "engine/Tools.h"

namespace engine
{
    bool ScreenShader::usesTime(std::string_view text)
    {
        constexpr std::string_view WORD = "time";
        const auto isLetter = [](char letter) { return std::isalnum((unsigned char)letter) != 0 || letter == '_'; };
        CORE_ASSERT(!isLetter(' '));
        // Bounded: each time takes another line
        while (!text.empty())
        {
            const std::string_view line = text.substr(0, text.find('\n'));
            text.remove_prefix(std::min(line.size() + 1, text.size()));
            const std::string_view code = line.substr(0, line.find("//"));
            for (std::size_t at = code.find(WORD); at != std::string_view::npos; at = code.find(WORD, at + 1))
            {
                const std::size_t end = at + WORD.size();
                if ((at == 0 || !isLetter(code[at - 1])) && (end == code.size() || !isLetter(code[end])))
                {
                    return true;
                }
            }
        }
        return false;
    }

    void ScreenShader::onRead(const std::string& text)
    {
        mShader = {};
        mIsMoving = usesTime(text);
        CORE_ASSERT(!mShader.isLoaded());
    }

    Shader* ScreenShader::getShader()
    {
        std::string made;
        if (takeMade(made))
        {
            CORE_ASSERT(isWindowOpen());
            mShader = Shader(shaders::PICTURE_VERT, made.c_str());
            if (!mShader.isLoaded())
            {
                fail("the graphics driver found a mistake in " + getPath());
            }
        }
        CORE_ASSERT(!mShader.isLoaded() || !getPath().empty());
        return mShader.isLoaded() ? &mShader : nullptr;
    }
}
