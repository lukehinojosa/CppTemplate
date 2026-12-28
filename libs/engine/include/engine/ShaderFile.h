#pragma once

#include <memory>
#include <string>
#include <string_view>
#include <vector>

#include "Math.h"
#include "WatchedFiles.h"

namespace engine
{
    // A shader of the game's own that's used by its file, such as assets/shaders/waves.frag.hlsl, which
    // tools/build_shaders.py converts. ScreenShader and SceneShader are made from this.
    class ShaderFile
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

        // Whether it's of any of the kinds that are used this way
        [[nodiscard]] static bool isOne(std::string_view path);
        // Out of a shader's text, without needing a window
        static Settings readSettings(std::string_view text);
        virtual ~ShaderFile() = default;

        // Where what tools/build_shaders.py makes of it goes, for OpenGL and for everything else
        static std::vector<std::string> listMade(const std::string& path);

        // Reads its settings, and again when the file has been edited. True when they may be others than before.
        [[nodiscard]] bool follow(const std::string& path);
        const std::string& getPath() const { return mPath; }
        // Kept by whoever goes through them, as the file can be edited at any time
        const std::shared_ptr<const Settings>& getSettings() const { return mpSettings; }
        // Why it can't be used, or nothing
        const std::string& getProblem() const { return mProblem; }

    protected:
        explicit ShaderFile(const char* pEnding);
        ShaderFile(ShaderFile&&) = default;
        ShaderFile& operator=(ShaderFile&&) = default;

        // After it has been read, with nothing when there's no such file
        virtual void onRead(const std::string& text) = 0;
        // What was made of it for this version of the engine. True only the first time after it has been read.
        [[nodiscard]] bool takeMade(std::string& made);
        // Says so in the log as well
        void fail(const std::string& problem);

    private:
        void read();

        const char* mpEnding;
        std::string mPath;
        std::string mProblem;
        std::shared_ptr<const Settings> mpSettings = std::make_shared<const Settings>();
        WatchedFiles mWatched;
        bool mIsTried = false;
    };
}
