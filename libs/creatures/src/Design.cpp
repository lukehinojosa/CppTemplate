#include "creatures/Design.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <span>

#include <core/DataVisitor.h>
#include <engine/Storage.h>
#include <engine/Tools.h>

#include "core/Assert.h"

namespace creatures
{
    namespace
    {
        constexpr std::array<const char*, 5> LIMB_KINDS = { "leg", "arm", "neck", "tail", "feeler" };
        constexpr std::array<const char*, 2> HIP_KINDS = { "ball", "upright" };
        constexpr std::array<const char*, 3> SHAPES = { "ball", "box", "cone" };
        constexpr std::size_t MOST_JOINTS = 24;
        constexpr std::size_t MOST_SPINE = 64;
        constexpr std::size_t MOST_DETAILS = 200;

        // Written as a word
        template<typename Visitor, typename Kind> void visitKind(Visitor& v, const char* pName, Kind& kind, std::span<const char* const> words)
        {
            std::string word = words[(std::size_t)kind];
            v(pName, word);
            for (std::size_t i = 0; i < words.size(); i++)
            {
                kind = word == words[i] ? (Kind)i : kind;
            }
        }

        // Written as on web pages, such as #ff8800
        template<typename Visitor> void visitColor(Visitor& v, const char* pName, engine::Color& color)
        {
            std::string text = color.a == 0 ? "" : engine::format("#%02x%02x%02x", color.r, color.g, color.b);
            v(pName, text);
            if (text.size() == 7 && text[0] == '#')
            {
                const unsigned long number = std::strtoul(text.c_str() + 1, nullptr, 16);
                color = { (unsigned char)(number >> 16 & 255), (unsigned char)(number >> 8 & 255), (unsigned char)(number & 255), 255 };
            }
        }

        template<typename Visitor> void visitPoint(Visitor& v, SpinePoint& point)
        {
            v("place", point.place);
            v("radius", point.radius);
            v("flatness", point.flatness);
        }

        template<typename Visitor> void visitLimb(Visitor& v, LimbDesign& limb)
        {
            v("name", limb.name);
            visitKind(v, "kind", limb.kind, LIMB_KINDS);
            v("spine_point", limb.spinePoint);
            v("joints", limb.joints);
            v("radii", limb.radii);
            visitKind(v, "hip", limb.hip, HIP_KINDS);
            v("most_bend", limb.mostBend);
            v("foot", limb.foot);
            v("jaw", limb.hasJaw);
            v("mirrored", limb.isMirrored);
            v("grabs", limb.canGrab);
            v("strikes", limb.canStrike);
            visitColor(v, "color", limb.color);
        }

        template<typename Visitor> void visitDetail(Visitor& v, Detail& detail)
        {
            visitKind(v, "shape", detail.shape, SHAPES);
            v("limb", detail.limb);
            v("part", detail.part);
            v("place", detail.place);
            v("size", detail.size);
            v("turn", detail.turn);
            v("mirrored", detail.isMirrored);
            visitColor(v, "color", detail.color);
        }

        template<typename T, typename VisitOne> core::Data writeAll(const std::vector<T>& things, VisitOne visitOne)
        {
            core::Data list = core::Data::makeList();
            for (T thing : things)
            {
                core::Data group = core::Data::makeGroup();
                core::DataWriter writer(group);
                visitOne(writer, thing);
                list.add(std::move(group));
            }
            return list;
        }

        template<typename T, typename VisitOne> void readAll(const core::Data& list, std::vector<T>& things, VisitOne visitOne)
        {
            things.clear();
            things.resize(list.getCount());
            for (std::size_t i = 0; i < things.size(); i++)
            {
                core::DataReader reader(list.at(i));
                visitOne(reader, things[i]);
            }
        }

        [[nodiscard]] bool isFinite(engine::Vector3 v)
        {
            return std::isfinite(v.x) && std::isfinite(v.y) && std::isfinite(v.z);
        }

        // Empty when nothing is wrong
        std::string findFault(const LimbDesign& limb, std::size_t spinePoints)
        {
            if (limb.joints.size() < 2 || limb.joints.size() > MOST_JOINTS || limb.joints.size() != limb.radii.size())
            {
                return limb.name + " needs from 2 to 24 joints, with a radius for each";
            }
            if (limb.spinePoint < 0 || (std::size_t)limb.spinePoint >= spinePoints)
            {
                return limb.name + " hangs on a spine point that isn't there";
            }
            for (std::size_t i = 0; i < limb.joints.size(); i++)
            {
                const bool isApart = i == 0 || engine::distance(limb.joints[i - 1], limb.joints[i]) > 1e-4f;
                if (!isFinite(limb.joints[i]) || !(limb.radii[i] > 0.0f) || !isApart)
                {
                    return limb.name + " has two joints in one place, or a radius that isn't above 0";
                }
            }
            CORE_ASSERT(limb.joints.size() >= 2);
            return {};
        }

        std::string findFault(const Style& style)
        {
            const bool isFine = style.swing > 0.0f && style.leastGround > 0.0f && style.leastGround <= style.mostGround && style.mostGround < 1.0f;
            CORE_ASSERT(std::isfinite(style.ground));
            return style.gaits.empty() || !isFine ? "the style needs a gait, and shares of a step between 0 and 1" : "";
        }
    }

    const Detail* findSnout(const Design& design)
    {
        const Detail* pBest = nullptr;
        for (const LimbDesign& limb : design.limbs)
        {
            float furthest = limb.joints.empty() ? 0.0f : limb.joints.back().z + limb.radii.back();
            for (const Detail& detail : design.details)
            {
                const bool isPart = limb.kind == LimbKind::NECK && detail.limb == limb.name && detail.part < 0;
                const bool isFurther = isPart && detail.place.z + detail.size.z / 2.0f > furthest;
                pBest = isFurther ? &detail : pBest;
                furthest = isFurther ? detail.place.z + detail.size.z / 2.0f : furthest;
            }
        }
        CORE_ASSERT(pBest == nullptr || !pBest->limb.empty());
        CORE_ASSERT(design.details.size() < 100000);
        return pBest;
    }

    engine::Vector3 mirror(engine::Vector3 place)
    {
        return { -place.x, place.y, place.z };
    }

    core::Result<bool> Design::check() const
    {
        if (spine.size() < 2 || spine.size() > MOST_SPINE)
        {
            return core::Result<bool>::failure("the spine needs from 2 to 64 points");
        }
        for (std::size_t i = 0; i < spine.size(); i++)
        {
            const bool isApart = i == 0 || engine::distance(spine[i - 1].place, spine[i].place) > 1e-4f;
            if (!isFinite(spine[i].place) || !(spine[i].radius > 0.0f) || !(spine[i].flatness > 0.0f) || !isApart)
            {
                return core::Result<bool>::failure("the spine has two points in one place, or a size that isn't above 0");
            }
        }
        for (const LimbDesign& limb : limbs)
        {
            const std::string fault = findFault(limb, spine.size());
            if (!fault.empty())
            {
                return core::Result<bool>::failure(fault);
            }
        }
        const std::string fault = findFault(style);
        if (!fault.empty())
        {
            return core::Result<bool>::failure(fault);
        }
        if (getAllLimbs().size() > MOST_LIMBS || details.size() > MOST_DETAILS)
        {
            return core::Result<bool>::failure("it has more than 64 limbs or 200 details");
        }
        CORE_ASSERT(getHipHeight() > 0.0f);
        return true;
    }

    bool LimbDesign::hasBlade() const
    {
        if (kind != LimbKind::LEG || joints.size() < 4)
        {
            return false;
        }
        const engine::Vector3 line = joints.back() - joints.front();
        CORE_ASSERT(dot(line, line) > 0.0f);
        const auto findOff = [this, line](std::size_t i)
        {
            const engine::Vector3 way = joints[i] - joints.front();
            return way - line * (dot(way, line) / dot(line, line));
        };
        const engine::Vector3 first = findOff(1);
        const engine::Vector3 second = findOff(2);
        CORE_ASSERT(std::isfinite(dot(first, second)));
        return dot(first, second) < 0.0f && dot(first, first) < dot(second, second);
    }

    float Design::getHipHeight() const
    {
        float sum = 0.0f;
        int legs = 0;
        for (const LimbDesign& limb : limbs)
        {
            if (limb.kind == LimbKind::LEG && !limb.joints.empty())
            {
                sum += limb.joints.front().y;
                legs++;
            }
        }
        CORE_ASSERT(std::isfinite(sum));
        const float middle = spine.empty() ? 1.0f : spine[spine.size() / 2].place.y;
        return std::max(legs > 0 ? sum / (float)legs : middle, 0.001f);
    }

    std::vector<LimbDesign> Design::getAllLimbs() const
    {
        std::vector<LimbDesign> all;
        all.reserve(limbs.size() * 2);
        for (const LimbDesign& limb : limbs)
        {
            all.push_back(limb);
            if (limb.isMirrored)
            {
                LimbDesign other = limb;
                std::transform(limb.joints.begin(), limb.joints.end(), other.joints.begin(), mirror);
                all.push_back(std::move(other));
            }
        }
        CORE_ASSERT(all.size() >= limbs.size());
        CORE_ASSERT(all.size() <= limbs.size() * 2);
        return all;
    }

    core::Data writeDesign(const Design& design)
    {
        Design copy = design; // Visiting wants something it could change
        core::Data data = core::Data::makeGroup();
        core::DataWriter writer(data);
        int version = Design::VERSION;
        writer("version", version);
        writer("name", copy.name);
        visitColor(writer, "color", copy.color);
        visitColor(writer, "belly", copy.belly);
        data.set("spine", writeAll(copy.spine, [](core::DataWriter& v, SpinePoint& point) { visitPoint(v, point); }));
        data.set("limbs", writeAll(copy.limbs, [](core::DataWriter& v, LimbDesign& limb) { visitLimb(v, limb); }));
        data.set("details", writeAll(copy.details, [](core::DataWriter& v, Detail& detail) { visitDetail(v, detail); }));
        data.set("moves_like", copy.style.name);
        data.set("style", core::toData(copy.style));
        CORE_ASSERT(data.has("spine") && data.has("limbs"));
        CORE_ASSERT(data.get("version").getWhole() == Design::VERSION);
        return data;
    }

    core::Result<Design> readDesign(const core::Data& data)
    {
        const std::int64_t version = data.get("version").getWhole(Design::VERSION);
        if (!data.isGroup() || version > Design::VERSION)
        {
            return core::Result<Design>::failure(data.isGroup() ? "it was made by a newer version of the game" : "it isn't a creature");
        }
        Design design;
        core::DataReader reader(data);
        reader("name", design.name);
        visitColor(reader, "color", design.color);
        visitColor(reader, "belly", design.belly);
        readAll(data.get("spine"), design.spine, [](core::DataReader& v, SpinePoint& point) { visitPoint(v, point); });
        readAll(data.get("limbs"), design.limbs, [](core::DataReader& v, LimbDesign& limb) { visitLimb(v, limb); });
        readAll(data.get("details"), design.details, [](core::DataReader& v, Detail& detail) { visitDetail(v, detail); });
        design.style = getStyle(data.get("moves_like").getText("dog"));
        core::fromData(data.get("style"), design.style);
        const core::Result<bool> checked = design.check();
        if (!checked)
        {
            return core::Result<Design>::failure(checked.getError());
        }
        CORE_ASSERT(!design.spine.empty());
        CORE_ASSERT(!design.style.gaits.empty());
        return design;
    }

    core::Result<Design> loadDesign(const std::string& path)
    {
        const core::Result<core::Data> data = engine::readData(path);
        if (!data)
        {
            return core::Result<Design>::failure(path + ": " + data.getError());
        }
        core::Result<Design> design = readDesign(data.getValue());
        return design ? std::move(design) : core::Result<Design>::failure(path + ": " + design.getError());
    }
}
