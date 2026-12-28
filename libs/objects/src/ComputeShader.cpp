#include "objects/ComputeShader.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdlib>
#include <string>
#include <utility>

#include <core/Assert.h>
#include <engine/EffectDesign.h>
#include <engine/Lighting.h>
#include <engine/Mesh.h>
#include <engine/Tools.h>

#include "objects/HandChange.h"
#include "objects/Shape.h"
#include "objects/World.h"

namespace objects
{
    namespace
    {
        using Makes = engine::SceneShader::Kind;

        // In the space of an object, as its scale has it
        engine::Vector3 findInside(const GameObject& object, engine::Vector3 place)
        {
            const engine::Vector3 scale = object.getWorldScale();
            const engine::Vector3 way = rotate(place - object.getWorldPosition(), inverse(object.getWorldTurn()));
            const auto shrink = [](float length, float by) { return std::abs(by) > 1.0e-6f ? length / by : 0.0f; };
            CORE_ASSERT(std::isfinite(way.x + way.y + way.z));
            return { shrink(way.x, scale.x), shrink(way.y, scale.y), shrink(way.z, scale.z) };
        }
    }

    void ComputeShader::visit(Properties& values)
    {
        static constexpr std::array<std::string_view, 9> TAKEN = { "file", "count", "picture", "glowing", "width", "height", "smooth", "reactsTo", "on" };
        values("file", file, { .help = "A shader that moves points or paints a picture. The Project window's + makes new ones.", .files = engine::SceneShader::ENDING });
        mValues.follow(mShader, file) ? restart() : void();
        const bool isPoints = getKind() == Makes::POINTS;
        const bool isPicture = getKind() == Makes::PICTURE;
        values("count", count, { .help = "How many points. Phones and headsets have no more than 16384.", .least = 1.0, .most = 262144.0, .isUsed = isPoints });
        const auto listPictures = []() { return std::vector<std::string>(engine::listUsualPictures().begin(), engine::listUsualPictures().end()); };
        values("picture", picture, { .help = "What each point looks like", .suggest = listPictures, .isUsed = isPoints });
        values("glowing", isGlowing, { .help = "It shines by itself, rather than being lit or covering what's behind it", .isUsed = isPoints || isPicture });
        values("width", width, { .help = "Of the picture", .unit = "pixels", .least = 1.0, .most = (double)engine::ComputedPicture::MOST_SIZE, .isUsed = isPicture });
        values("height", height, { .help = "Of the picture", .unit = "pixels", .least = 1.0, .most = (double)engine::ComputedPicture::MOST_SIZE, .isUsed = isPicture });
        values("smooth", isSmooth, { .help = "Its pixels run into each other, rather than being seen as squares", .isUsed = isPicture });
        values("reactsTo", reactsTo, { .help = "Something whose place the shader is told, for those that go by it", .isUsed = isPoints || isPicture });
        mValues.visit(values, TAKEN);
        CORE_ASSERT(mShader.getPath() == file);
    }

    void ComputeShader::connect(Events& events)
    {
        events.can("restart", [this]() { restart(); }, "From the start");
    }

    void ComputeShader::onChanged()
    {
        const bool isPlaying = hasObject() && getWorld().isPlaying();
        isPlaying ? void() : restart(); // So that it's seen at once
        CORE_ASSERT(count > 0 || !isPlaying);
    }

    void ComputeShader::onStart()
    {
        restart();
    }

    void ComputeShader::suit()
    {
        (void)mValues.follow(mShader, file);
        core::Data values = core::Data::makeGroup();
        for (const std::pair<std::string, std::string>& each : mShader.getSuits())
        {
            const std::string& text = each.second;
            const bool isYes = text == "yes";
            const bool isNumber = !text.empty() && text.find_first_not_of("0123456789") == std::string::npos;
            isYes || text == "no" ? values.set(each.first, isYes) : isNumber ? values.set(each.first, (int)std::strtol(text.c_str(), nullptr, 10)) : values.set(each.first, text);
        }
        CORE_ASSERT(values.isGroup());
        setValues(*this, values);
    }

    void ComputeShader::restart()
    {
        mPoints.clear();
        mPicture.clear();
        CORE_ASSERT(mPoints.isEmpty() && mPicture.isEmpty());
    }

    void ComputeShader::set(const std::string& name, engine::Vector4 value)
    {
        CORE_ASSERT(!name.empty());
        (void)mValues.follow(mShader, file);
        mValues.set(name, value);
    }

    float ComputeShader::getNumber(const std::string& name)
    {
        CORE_ASSERT(!name.empty());
        (void)mValues.follow(mShader, file);
        return mValues.getNumber(name);
    }

    std::string ComputeShader::getProblem() const
    {
        CORE_ASSERT(mShader.getPath() == file || !file.empty() || mShader.getProblem().empty());
        if (!mShader.getProblem().empty() || file.empty())
        {
            return mShader.getProblem();
        }
        const bool isBare = getKind() == Makes::PICTURE && hasObject() && getObject().get<Shape>() == nullptr;
        return isBare ? "it paints a picture, which needs a Shape beside it to be seen on" : std::string();
    }

    engine::SceneStep ComputeShader::findStep(float dt) const
    {
        engine::SceneStep step;
        step.seconds = dt;
        const GameObject* pOther = reactsTo.get(getWorld());
        if (pOther == nullptr || !pOther->isActive())
        {
            return step;
        }
        const engine::Vector3 inside = findInside(getObject(), pOther->getWorldPosition());
        const Shape* pShape = getObject().get<Shape>();
        const bool isLying = pShape == nullptr || pShape->form == Shape::Form::PLANE;
        const engine::Vector3 scale = getObject().getWorldScale();
        step.other = inside;
        step.otherPlace = { inside.x + 0.5f, isLying ? inside.z + 0.5f : 0.5f - inside.y };
        step.otherAway = isLying ? std::abs(inside.y * scale.y) : std::max(std::abs(inside.z) - 0.5f, 0.0f) * std::abs(scale.z);
        CORE_ASSERT(std::isfinite(step.otherPlace.x + step.otherPlace.y));
        CORE_ASSERT(step.otherAway >= 0.0f);
        return step;
    }

    void ComputeShader::advance(float dt)
    {
        constexpr float LONGEST = 0.1f; // Seconds, however long the last frame took
        CORE_ASSERT(dt >= 0.0f);
        mValues.follow(mShader, file) ? restart() : void();
        engine::ComputeShader* pShader = mShader.getShader();
        if (pShader == nullptr)
        {
            return;
        }
        mValues.tell(*pShader);
        const engine::SceneStep step = findStep(std::min(dt, LONGEST));
        if (getKind() == Makes::POINTS)
        {
            mPoints.step(*pShader, count, step);
            return;
        }
        CORE_ASSERT(getKind() == Makes::PICTURE);
        mPicture.update(*pShader, width, height, step);
        mPicture.setSmooth(isSmooth);
    }

    void ComputeShader::onUpdate(float dt)
    {
        advance(dt);
    }

    void ComputeShader::onDrawSoon(const Showing& showing)
    {
        mValues.follow(mShader, file) ? restart() : void();
        if (!file.empty() && mPoints.isEmpty() && mPicture.isEmpty())
        {
            advance(0.0f); // How it starts, until something has it go on
        }
        CORE_ASSERT(hasObject());
        mPoints.prepare(showing.whole, getObject().getPlace(), { picture, isGlowing }, showing.lighting.fog, showing.lighting.sun.direction);
    }

    void ComputeShader::onDrawLast(const Drawing& drawing)
    {
        if (drawing.pView == nullptr || drawing.lighting.isShowingPart() || mPoints.isEmpty())
        {
            return;
        }
        CORE_ASSERT(!drawing.lighting.isCasting());
        mPoints.draw(*drawing.pView, getObject().getPlace(), { picture, isGlowing }, drawing.lighting.fog, drawing.lighting.sun.direction);
    }

    void ComputeShader::dress(engine::Material& material) const
    {
        if (mPicture.isEmpty())
        {
            return;
        }
        const engine::TextureHandle& shown = mPicture.getHandle();
        CORE_ASSERT(shown.id != 0);
        material.textures[0] = shown;
        if (isGlowing)
        {
            material.color = engine::BLACK;
            material.surface.glow = engine::WHITE;
            material.surface.glowMap = shown;
        }
    }
}
