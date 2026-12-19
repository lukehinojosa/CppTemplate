#include "engine/Atmosphere.h"

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <numbers>

#include "AirTables.h"
#include "core/Assert.h"

namespace engine
{
    namespace
    {
        constexpr float GAS = 8.31446f;
        constexpr float SOUND_IN_AIR = 1.4f;
        constexpr float THIN = 80.0f; // A power of e this far down is nothing

        // How much of the pressure is left after a climb through air whose temperature changes evenly
        float climb(const Atmosphere& air, float height, float from, float to)
        {
            const float pull = air.gravity * air.molarMass / GAS;
            CORE_ASSERT(from > 0.0f && to > 0.0f);
            CORE_ASSERT(height >= 0.0f);
            const float change = to - from;
            const float power = std::abs(change) < 0.01f ? pull * height / from : pull * height / change * std::log(to / from);
            return std::exp(-std::min(power, THIN));
        }
    }

    AirState Atmosphere::getAir(float height) const
    {
        if (!CORE_ASSERT(!temperatures.empty()) || !CORE_ASSERT(radius > 0.0f))
        {
            return {};
        }
        // Gravity weakens on the way up, which is the same as not having climbed quite so far
        const auto shorten = [this](float metres) { return radius * std::max(metres, 0.0f) / (radius + std::max(metres, 0.0f)); };
        const float wanted = shorten(height);
        float pressure = surfacePressure;
        float kelvin = temperatures.front().kelvin;
        float from = 0.0f;
        for (const AirTemperature& next : temperatures)
        {
            const float to = std::max(next.height, from);
            if (to >= wanted)
            {
                const float reached = to > from ? lerp(kelvin, next.kelvin, (wanted - from) / (to - from)) : next.kelvin;
                pressure *= climb(*this, wanted - from, kelvin, reached);
                kelvin = reached;
                from = wanted;
                break;
            }
            pressure *= climb(*this, to - from, kelvin, next.kelvin);
            kelvin = next.kelvin;
            from = to;
        }
        pressure *= climb(*this, wanted - from, kelvin, kelvin);
        const float perKilogram = GAS * kelvin / molarMass;
        return { kelvin, pressure, pressure / perKilogram, std::sqrt(SOUND_IN_AIR * perKilogram) };
    }

    float Atmosphere::getThickness(const AirLayer& layer, float height) const
    {
        CORE_ASSERT(layer.height > 0.0f);
        CORE_ASSERT(layer.amount >= 0.0f);
        const float up = std::max(height, 0.0f);
        if (layer.shape == AirShape::AIR)
        {
            return getAir(up).density / std::max(getAir(0.0f).density, 1e-6f) * layer.amount;
        }
        if (layer.shape == AirShape::BAND)
        {
            return std::max(1.0f - std::abs(up - layer.middle) / layer.height, 0.0f) * layer.amount;
        }
        return std::exp(-std::min(up / layer.height, THIN)) * layer.amount;
    }

    SunLight Atmosphere::getSun(Vector3 direction, float height) const
    {
        if (!CORE_ASSERT(length(direction) > 0.0f) || !CORE_ASSERT(top > 0.0f))
        {
            return {};
        }
        AirTables tables;
        tables.makeHeights(*this);
        const Vector3 way = normalize(direction);
        const Vector3 light = multiply(tables.followSun(height / AirTables::METRES, way.y), sunlight);
        const float most = std::max({ light.x, light.y, light.z });
        SunLight sun{ .direction = way, .intensity = most, .size = sunSize };
        if (most > 0.0f)
        {
            const auto toShown = [most](float part) { return (unsigned char)std::lround(std::pow(part / most, 1.0f / 2.2f) * 255.0f); };
            sun.color = { toShown(light.x), toShown(light.y), toShown(light.z), 255 };
        }
        return sun;
    }

    Atmosphere makeEarthAir(float scale)
    {
        Atmosphere air;
        if (!CORE_ASSERT(scale > 0.0f))
        {
            return air;
        }
        const float closer = 1.0f / scale; // A smaller world has to do as much in a shorter way
        const AirLayer clear = { .shape = AirShape::AIR, .scatter = Vector3{ 0.005802f, 0.013558f, 0.0331f } * closer };
        const AirLayer haze = { .shape = AirShape::THINS, .scatter = Vector3{ 0.004f, 0.004f, 0.004f } * closer, .absorb = Vector3{ 0.00044f, 0.00044f, 0.00044f } * closer, .forwards = 0.8f, .height = 1200.0f * scale };
        const AirLayer ozone = { .shape = AirShape::BAND, .absorb = Vector3{ 0.00065f, 0.001881f, 0.000085f } * closer, .height = 15000.0f * scale, .middle = 25000.0f * scale };
        air.layers = { clear, haze, ozone };
        // The standard that aircraft instruments are set by
        air.temperatures = { { 0.0f, 288.15f }, { 11000.0f, 216.65f }, { 20000.0f, 216.65f }, { 32000.0f, 228.65f },
                             { 47000.0f, 270.65f }, { 51000.0f, 270.65f }, { 71000.0f, 214.65f }, { 84852.0f, 186.95f } };
        for (AirTemperature& temperature : air.temperatures)
        {
            temperature.height *= scale;
        }
        air.gravity *= closer;
        air.radius *= scale;
        air.top *= scale;
        CORE_ASSERT(!air.layers.empty());
        return air;
    }
}
