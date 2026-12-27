#pragma once

#include <memory>
#include <string>
#include <string_view>
#include <vector>

#include "Math.h"
#include "Shader.h"
#include "WatchedFiles.h"

namespace engine
{
    // A shader of the game's own that changes the finished 3D picture, for ScreenLook::shaders. It's a file such as
    // assets/shaders/waves.frag.hlsl, which tools/build_shaders.py converts; see "Shaders for a camera" in the README.
    class ScreenShader
    {
    public:
        // A value it has, which is told by a comment beside it: float height; // 0.01 from 0 to 0.1: How far it sways
        struct Setting
        {
            enum class Kind
            {
                NUMBER,
                WHOLE,
                FLAG,
                PLACE, // Two numbers
                COLOR
            };

            std::string name;
            std::string help;
            Kind kind = Kind::NUMBER;
            Vector4 usual{};
            float least = 0.0f; // The same as the next for no limits
            float most = 0.0f;

            [[nodiscard]] bool hasLimits() const { return most > least; }
        };
        using Settings = std::vector<Setting>;

        static constexpr const char* ENDING = ".frag.hlsl";
        [[nodiscard]] static bool isOne(std::string_view path) { return path.ends_with(ENDING); }
        // Out of a shader's text, without needing a window
        static Settings readSettings(std::string_view text);
        // The same for isMoving()
        [[nodiscard]] static bool usesTime(std::string_view text);
        // Where what tools/build_shaders.py makes of it goes, for OpenGL and for everything else
        static std::vector<std::string> listMade(const std::string& path);

        // Reads its settings, and again when the file has been edited. True when they may be others than before.
        [[nodiscard]] bool follow(const std::string& path);
        const std::string& getPath() const { return mPath; }
        // Kept by whoever goes through them, as the file can be edited at any time
        const std::shared_ptr<const Settings>& getSettings() const { return mpSettings; }
        // Whether it goes by the time, so that it changes a picture that's standing still
        [[nodiscard]] bool isMoving() const { return mIsMoving; }
        // Why it can't be used, or nothing
        const std::string& getProblem() const { return mProblem; }

        // Loads it the first time, which needs a window. Null when it can't be used.
        Shader* getShader();

    private:
        void read();

        std::string mPath;
        std::string mProblem;
        std::shared_ptr<const Settings> mpSettings = std::make_shared<const Settings>();
        WatchedFiles mWatched;
        Shader mShader;
        bool mIsTried = false;
        bool mIsMoving = false;
    };
}
