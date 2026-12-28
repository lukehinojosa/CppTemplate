#include "engine/SceneShader.h"

#include <algorithm>

#include "core/Assert.h"
#include "engine/Tools.h"

namespace engine
{
    SceneShader::Kind SceneShader::findKind(std::string_view text)
    {
        const bool isPicture = text.find("#include \"canvas.hlsli\"") != std::string_view::npos;
        const bool isPoints = text.find("#include \"points.hlsli\"") != std::string_view::npos;
        return isPoints ? Kind::POINTS : isPicture ? Kind::PICTURE : Kind::NONE;
    }

    SceneShader::Suits SceneShader::readSuits(std::string_view text)
    {
        constexpr std::string_view BEGINNING = "\n// Suits: ";
        Suits all;
        const std::size_t start = text.find(BEGINNING);
        if (start == std::string_view::npos)
        {
            return all;
        }
        std::string_view line = text.substr(start + BEGINNING.size());
        line = line.substr(0, line.find_first_of("\r\n"));
        // Bounded: each time takes another one of them
        while (!line.empty())
        {
            const std::string_view each = line.substr(0, line.find(','));
            const std::size_t name = each.find_first_not_of(' ');
            const std::size_t space = name != std::string_view::npos ? each.find(' ', name) : name;
            if (space != std::string_view::npos)
            {
                all.emplace_back(each.substr(name, space - name), each.substr(space + 1));
            }
            line.remove_prefix(std::min(each.size() + 1, line.size()));
        }
        CORE_ASSERT(all.size() <= text.size());
        return all;
    }

    void SceneShader::onRead(const std::string& text)
    {
        mShader = {};
        mKind = findKind(text);
        mSuits = readSuits(text);
        if (mKind == Kind::NONE && !text.empty())
        {
            fail(getPath() + " has to include points.hlsli or canvas.hlsli for a scene to show it");
        }
        CORE_ASSERT(!mShader.isLoaded());
    }

    ComputeShader* SceneShader::getShader()
    {
        std::string made;
        if (isWindowOpen() && !ComputeShader::isPossible() && getProblem().empty() && !getPath().empty())
        {
            fail(getPath() + " needs compute shaders, which there are none of here");
        }
        if (ComputeShader::isPossible() && takeMade(made))
        {
            CORE_ASSERT(isWindowOpen());
            mShader = ComputeShader(made.c_str());
            if (!mShader.isLoaded())
            {
                fail("the graphics driver found a mistake in " + getPath());
            }
        }
        CORE_ASSERT(!mShader.isLoaded() || !getPath().empty());
        return mShader.isLoaded() ? &mShader : nullptr;
    }
}
