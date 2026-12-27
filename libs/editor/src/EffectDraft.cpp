#include "editor/EffectDraft.h"

#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <utility>

#include <core/Assert.h>
#include <engine/Tools.h>
#include <engine/Effects.h>

#include "Text.h"

namespace editor
{
    using engine::EffectDesign;
    using engine::ParticleSettings;
    using Done = EffectDraft::Done;

    namespace
    {
        constexpr const char* LIGHT_NAME = "light";

        [[nodiscard]] bool isSameName(std::string_view one, std::string_view other)
        {
            CORE_ASSERT(!other.empty());
            return one.size() == other.size() && hasText(one, other);
        }

        engine::Color turnColor(engine::Color color, float degrees)
        {
            constexpr float MOST = 255.0f;
            constexpr float ROUND = 360.0f;
            const float highest = (float)std::max({ color.r, color.g, color.b }) / MOST;
            const float lowest = (float)std::min({ color.r, color.g, color.b }) / MOST;
            const float range = highest - lowest;
            if (range <= 0.0f || degrees == 0.0f)
            {
                return color;
            }
            const float r = (float)color.r / MOST;
            const float g = (float)color.g / MOST;
            const float b = (float)color.b / MOST;
            const float side = highest == r ? (g - b) / range : highest == g ? 2.0f + (b - r) / range : 4.0f + (r - g) / range;
            const float hue = std::fmod(side * 60.0f + degrees + ROUND * 3.0f, ROUND);
            engine::Color turned = engine::colorFromHsv(hue, range / highest, highest);
            turned.a = color.a;
            CORE_ASSERT(hue >= 0.0f && hue < ROUND);
            return turned;
        }

        engine::ParticleRange multiply(engine::ParticleRange range, float times)
        {
            CORE_ASSERT(times > 0.0f);
            return { range.low * times, range.high * times };
        }

        void resizeLayer(ParticleSettings& layer, const EffectDraft::Whole& whole)
        {
            constexpr float SHORTEST = 0.01f;
            const float quicker = whole.speed;
            CORE_ASSERT(whole.size > 0.0f && quicker > 0.0f && whole.many > 0.0f);
            layer.size = multiply(layer.size, whole.size);
            layer.speed = multiply(layer.speed, whole.size * quicker);
            layer.radius *= whole.size;
            layer.box = layer.box * whole.size;
            layer.offset = layer.offset * whole.size;
            layer.lift *= whole.size * quicker * quicker;
            layer.pull *= whole.size * quicker * quicker;
            layer.swirl *= whole.size * quicker;
            layer.drag *= quicker;
            layer.orbit *= quicker;
            layer.spin *= quicker;
            layer.stretch /= quicker;
            layer.delay /= quicker;
            layer.seconds /= quicker;
            layer.life = multiply(layer.life, 1.0f / quicker);
            layer.life = { std::max(layer.life.low, SHORTEST), std::max(layer.life.high, SHORTEST) };
            layer.rate *= whole.many * quicker;
            layer.burst = layer.burst > 0 ? std::max((int)std::lround((float)layer.burst * whole.many), 1) : 0;
            std::for_each(layer.colors.begin(), layer.colors.end(), [&whole](engine::ParticleColor& stop) { stop.color = turnColor(stop.color, whole.hue); });
            CORE_ASSERT(layer.life.low <= layer.life.high);
        }
    }

    bool EffectDraft::choose(int layer)
    {
        CORE_ASSERT(mDesign.layers.size() <= engine::Effects::MOST_LAYERS);
        if (layer < LIGHT || layer >= (int)mDesign.layers.size())
        {
            return false;
        }
        mChosen = layer;
        return true;
    }

    std::string EffectDraft::getName(int layer) const
    {
        CORE_ASSERT(layer >= LIGHT && layer < (int)mDesign.layers.size());
        if (layer == LIGHT)
        {
            return "Light";
        }
        const std::string& name = mDesign.layers[(std::size_t)layer].name;
        return name.empty() ? "Layer " + std::to_string(layer + 1) : name;
    }

    core::Result<int> EffectDraft::find(const std::string& name) const
    {
        using Found = core::Result<int>;
        const int count = (int)mDesign.layers.size();
        if (isSameName(name, LIGHT_NAME))
        {
            return LIGHT;
        }
        for (int i = 0; i < count; i++)
        {
            if (isSameName(name, getName(i)))
            {
                return i;
            }
        }
        const long number = std::strtol(name.c_str(), nullptr, 10);
        CORE_ASSERT(count <= (int)engine::Effects::MOST_LAYERS);
        return number >= 1 && number <= count ? Found((int)number - 1) : Found::failure("it has no layer called " + name);
    }

    void EffectDraft::change(EffectDesign design, const std::string& what, unsigned int gesture)
    {
        CORE_ASSERT(!what.empty());
        CORE_ASSERT(design.layers.size() <= engine::Effects::MOST_LAYERS);
        const bool isMore = gesture != 0 && gesture == mGesture && !mPast.empty() && mPast.back().what == what;
        if (!isMore)
        {
            mPast.push_back({ mDesign, what, mChosen, mStep });
            mPast.size() > MOST_STEPS ? (void)mPast.erase(mPast.begin()) : void();
        }
        mFuture.clear();
        mGesture = gesture;
        mDesign = std::move(design);
        mChosen = std::clamp(mChosen, LIGHT, (int)mDesign.layers.size() - 1);
        mStep = ++mLast;
        mVersion++;
    }

    Done EffectDraft::set(int layer, const std::string& name, const core::Data& given, unsigned int gesture)
    {
        EffectDesign next = mDesign;
        CORE_ASSERT(layer >= LIGHT && layer < (int)mDesign.layers.size());
        const engine::EffectValue<ParticleSettings>* pValue = layer != LIGHT ? engine::findParticleValue(name) : nullptr;
        const engine::EffectValue<engine::EffectLight>* pLit = layer == LIGHT ? engine::findLightValue(name) : nullptr;
        if (pValue == nullptr && pLit == nullptr)
        {
            return Done::failure(std::string(layer == LIGHT ? "a light" : "a layer") + " has no " + name + "; \"effect values\" lists what it has");
        }
        Done set = pValue != nullptr ? engine::setValue(next.layers[(std::size_t)layer], *pValue, given) : engine::setValue(next.light, *pLit, given);
        if (set.isOk() && next.write().write() != mDesign.write().write())
        {
            change(std::move(next), getName(layer) + ": " + name, gesture);
        }
        CORE_ASSERT(set.isOk() || !set.getError().empty());
        return set;
    }

    std::string EffectDraft::findFreeName(const std::string& name) const
    {
        const std::string wanted = name.empty() ? "Layer" : name;
        std::string free = wanted;
        for (std::size_t i = 2; i <= mDesign.layers.size() + 1; i++)
        {
            const auto it = std::find_if(mDesign.layers.begin(), mDesign.layers.end(), [&free](const ParticleSettings& layer) { return layer.name == free; });
            free = it != mDesign.layers.end() ? engine::format("%s %zu", wanted.c_str(), i) : free;
        }
        CORE_ASSERT(!free.empty());
        return free;
    }

    Done EffectDraft::addLayer(ParticleSettings layer)
    {
        if (mDesign.layers.size() >= engine::Effects::MOST_LAYERS)
        {
            return Done::failure("an effect has room for " + std::to_string(engine::Effects::MOST_LAYERS) + " layers");
        }
        EffectDesign next = mDesign;
        layer.name = findFreeName(layer.name);
        const std::string name = layer.name;
        next.layers.push_back(std::move(layer));
        change(std::move(next), "Add " + name);
        mChosen = (int)mDesign.layers.size() - 1;
        CORE_ASSERT(mChosen >= 0);
        return true;
    }

    Done EffectDraft::copyLayer(int layer)
    {
        if (layer < 0 || layer >= (int)mDesign.layers.size())
        {
            return Done::failure("an effect has one light");
        }
        CORE_ASSERT(!mDesign.layers.empty());
        return addLayer(mDesign.layers[(std::size_t)layer]);
    }

    void EffectDraft::removeLayer(int layer)
    {
        EffectDesign next = mDesign;
        CORE_ASSERT(layer >= LIGHT && layer < (int)mDesign.layers.size());
        const std::string name = getName(layer);
        if (layer == LIGHT)
        {
            next.light.strength = 0.0f;
        }
        else
        {
            next.layers.erase(next.layers.begin() + layer);
        }
        change(std::move(next), "Remove " + name);
        mChosen = std::clamp(mChosen, mDesign.layers.empty() ? LIGHT : 0, (int)mDesign.layers.size() - 1);
        CORE_ASSERT(mChosen < (int)mDesign.layers.size());
    }

    EffectDesign EffectDraft::resize(const EffectDesign& design, const Whole& whole)
    {
        constexpr float LEAST = 0.01f;
        const Whole fine = { std::max(whole.size, LEAST), std::max(whole.speed, LEAST), std::max(whole.many, LEAST), whole.hue };
        EffectDesign resized = design;
        std::for_each(resized.layers.begin(), resized.layers.end(), [&fine](ParticleSettings& layer) { resizeLayer(layer, fine); });
        resized.light.reach *= fine.size;
        resized.light.height *= fine.size;
        resized.light.strength *= fine.size * fine.size; // As it's further from what it shines on
        resized.light.delay /= fine.speed;
        resized.light.seconds /= fine.speed;
        resized.light.color = turnColor(resized.light.color, fine.hue);
        CORE_ASSERT(resized.layers.size() == design.layers.size());
        CORE_ASSERT(std::isfinite(resized.light.strength));
        return resized;
    }

    void EffectDraft::put(Step& step)
    {
        std::swap(mDesign, step.design);
        std::swap(mChosen, step.chosen);
        std::swap(mStep, step.number);
        mChosen = std::clamp(mChosen, LIGHT, (int)mDesign.layers.size() - 1);
        mGesture = 0;
        mVersion++;
        CORE_ASSERT(mDesign.layers.size() <= engine::Effects::MOST_LAYERS);
    }

    bool EffectDraft::undo()
    {
        if (mPast.empty())
        {
            return false;
        }
        Step step = std::move(mPast.back());
        mPast.pop_back();
        put(step);
        mFuture.push_back(std::move(step));
        CORE_ASSERT(!mFuture.empty());
        return true;
    }

    bool EffectDraft::redo()
    {
        if (mFuture.empty())
        {
            return false;
        }
        Step step = std::move(mFuture.back());
        mFuture.pop_back();
        put(step);
        mPast.push_back(std::move(step));
        CORE_ASSERT(!mPast.empty());
        return true;
    }
}
