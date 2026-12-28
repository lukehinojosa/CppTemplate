#include "objects/CameraShader.h"

#include <array>

#include <core/Assert.h>

namespace objects
{
    void CameraShader::visit(Properties& values)
    {
        static constexpr std::array<std::string_view, 2> TAKEN = { "file", "on" };
        values("file", file, { .help = "A shader made for a camera. The Project window's + makes new ones.", .files = engine::ScreenShader::ENDING });
        (void)mValues.follow(mShader, file);
        mValues.visit(values, TAKEN);
        CORE_ASSERT(mShader.getPath() == file);
    }

    void CameraShader::set(const std::string& name, engine::Vector4 value)
    {
        CORE_ASSERT(!name.empty());
        (void)mValues.follow(mShader, file);
        mValues.set(name, value);
    }

    float CameraShader::getNumber(const std::string& name)
    {
        CORE_ASSERT(!name.empty());
        (void)mValues.follow(mShader, file);
        return mValues.getNumber(name);
    }

    engine::ScreenShader& CameraShader::prepare()
    {
        (void)mValues.follow(mShader, file);
        if (engine::Shader* pShader = mShader.getShader())
        {
            mValues.tell(*pShader);
        }
        CORE_ASSERT(mShader.getPath() == file);
        return mShader;
    }
}
