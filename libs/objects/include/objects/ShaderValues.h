#pragma once

#include <memory>
#include <span>
#include <string>
#include <string_view>
#include <vector>

#include <engine/ShaderFile.h>

#include "Property.h"

namespace engine
{
    class ComputeShader;
    class Shader;
}

namespace objects
{
    // The values that a shader of the game's own has, for the component that uses it
    class ShaderValues
    {
    public:
        // Reads the file when it's another one, or has been edited, which is when this is true. Values keep going by their names.
        [[nodiscard]] bool follow(engine::ShaderFile& shader, const std::string& file);
        // Lists them, but for any with the name of something that the component has itself
        void visit(Properties& values, std::span<const std::string_view> taken);

        // Nothing happens when it has none by that name
        void set(const std::string& name, engine::Vector4 value);
        // The number, or the first of them. 0 when it has none by that name.
        float getNumber(const std::string& name) const;

        void tell(engine::Shader& shader) const { tellAll(shader); }
        void tell(engine::ComputeShader& shader) const { tellAll(shader); }

    private:
        using Settings = engine::ShaderFile::Settings;

        Property describe(const std::shared_ptr<const Settings>& settings, std::size_t which);
        // The number of settings when there's none
        std::size_t find(const std::string& name) const;
        template<typename T> void tellAll(T& shader) const;

        std::shared_ptr<const Settings> mpSettings = std::make_shared<const Settings>();
        std::vector<engine::Vector4> mValues; // One for each of them
    };
}
