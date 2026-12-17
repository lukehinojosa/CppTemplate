#include "creatures/Moves.h"

#include <algorithm>
#include <cmath>

#include <engine/Storage.h>

#include "core/Assert.h"

using engine::Vector3;

namespace creatures
{
    namespace
    {
        constexpr float STILL = 0.01f; // A paw that moves less than this many hip heights stays put
        constexpr std::size_t MOST_FRAMES = 4096;

        int findName(const std::vector<std::string>& names, std::string_view name)
        {
            const auto it = std::find(names.begin(), names.end(), name);
            CORE_ASSERT(names.size() < 100000);
            return it == names.end() ? -1 : (int)(it - names.begin());
        }

        std::vector<std::string> getNames(const core::Data& group)
        {
            std::vector<std::string> names;
            names.reserve(group.getCount());
            for (std::size_t i = 0; i < group.getCount(); i++)
            {
                names.push_back(group.getName(i));
            }
            CORE_ASSERT(names.size() == group.getCount());
            return names;
        }
    }

    float Moves::Move::getEvent(std::string_view event, float fallback) const
    {
        const auto it = std::find_if(events.begin(), events.end(), [event](const Event& one) { return one.name == event; });
        CORE_ASSERT(seconds > 0.0f);
        return it == events.end() ? fallback : it->seconds;
    }

    int Moves::find(std::string_view name) const
    {
        const auto it = std::find_if(mMoves.begin(), mMoves.end(), [name](const Move& move) { return move.name == name; });
        CORE_ASSERT(!name.empty());
        return it == mMoves.end() ? -1 : (int)(it - mMoves.begin());
    }

    int Moves::findBone(std::string_view name) const
    {
        return findName(mBones, name);
    }

    int Moves::findPaw(std::string_view name) const
    {
        return findName(mPaws, name);
    }

    Moves::Between Moves::findFrames(const Move& move, float part)
    {
        CORE_ASSERT(move.frames > 0);
        CORE_ASSERT(std::isfinite(part));
        const int count = (int)move.frames;
        // A loop's last frame leads back to its first
        const float wrapped = move.isLoop ? part - std::floor(part) : std::clamp(part, 0.0f, 1.0f);
        const float at = wrapped * (float)(move.isLoop ? count : count - 1);
        const int first = std::min((int)at, count - 1);
        const float s = at - (float)first;
        Between between{};
        for (int i = 0; i < 4; i++)
        {
            const int frame = first + i - 1;
            between.frames[i] = (std::size_t)(move.isLoop ? (frame + count) % count : std::clamp(frame, 0, count - 1));
        }
        between.weights[0] = ((2.0f - s) * s - 1.0f) * s / 2.0f;
        between.weights[1] = ((3.0f * s - 5.0f) * s * s + 2.0f) / 2.0f;
        between.weights[2] = ((4.0f - 3.0f * s) * s + 1.0f) * s / 2.0f;
        between.weights[3] = (s - 1.0f) * s * s / 2.0f;
        return between;
    }

    Vector3 Moves::getBend(const Move& move, int bone, float part) const
    {
        Vector3 bend{};
        if (!CORE_ASSERT(bone >= 0 && bone < (int)mBones.size()))
        {
            return bend;
        }
        const Between between = findFrames(move, part);
        for (int i = 0; i < 4; i++)
        {
            bend += move.bends[between.frames[i] * mBones.size() + (std::size_t)bone] * between.weights[i];
        }
        CORE_ASSERT(std::isfinite(dot(bend, bend)));
        return bend;
    }

    Vector3 Moves::getPlace(const Move& move, float part) const
    {
        Vector3 place{};
        const Between between = findFrames(move, part);
        CORE_ASSERT(move.places.size() == move.frames);
        for (int i = 0; i < 4; i++)
        {
            place += move.places[between.frames[i]] * between.weights[i];
        }
        CORE_ASSERT(std::isfinite(dot(place, place)));
        return place;
    }

    PawPlace Moves::getPaw(const Move& move, int paw, float part) const
    {
        PawPlace place;
        if (!CORE_ASSERT(paw >= 0 && paw < (int)mPaws.size()))
        {
            return place;
        }
        const Between between = findFrames(move, part);
        for (int i = 0; i < 4; i++)
        {
            const PawPlace& frame = move.paws[between.frames[i] * mPaws.size() + (std::size_t)paw];
            place.offset += frame.offset * between.weights[i];
            place.heel += frame.heel * between.weights[i];
        }
        place.offset.y = std::max(place.offset.y, 0.0f);
        CORE_ASSERT(std::isfinite(place.heel));
        return place;
    }

    std::vector<Vector3> Moves::readRows(const core::Data& rows, float scale)
    {
        std::vector<Vector3> read;
        for (std::size_t i = 0; i < std::min(rows.getCount(), MOST_FRAMES); i++)
        {
            const core::Data& row = rows.at(i);
            read.push_back(Vector3{ (float)row.at(0).getNumber(), (float)row.at(1).getNumber(), (float)row.at(2).getNumber() } * scale);
        }
        CORE_ASSERT(read.size() <= MOST_FRAMES);
        CORE_ASSERT(std::isfinite(scale));
        return read;
    }

    bool Moves::readMove(const std::string& name, const core::Data& data)
    {
        Move move;
        move.name = name;
        move.seconds = std::max((float)data.get("seconds").getNumber(1.0), 0.01f);
        move.speed = (float)data.get("speed").getNumber();
        move.isLoop = data.get("loop").getFlag();
        move.places = readRows(data.get("place"), 1.0f);
        move.frames = move.places.size();
        if (move.frames < 2 || data.get("bones").getCount() != mBones.size() || data.get("paws").getCount() != mPaws.size())
        {
            return false;
        }
        move.bends.resize(move.frames * mBones.size());
        move.usual.resize(mBones.size());
        for (std::size_t bone = 0; bone < mBones.size(); bone++)
        {
            const std::vector<Vector3> rows = readRows(data.get("bones").get(mBones[bone]), engine::toRadians(1.0f));
            for (std::size_t i = 0; i < std::min(rows.size(), move.frames); i++)
            {
                move.bends[i * mBones.size() + bone] = rows[i];
                move.usual[bone] += rows[i] / (float)move.frames;
            }
        }
        move.paws.resize(move.frames * mPaws.size());
        move.isPawBusy.resize(mPaws.size());
        for (std::size_t paw = 0; paw < mPaws.size(); paw++)
        {
            const core::Data& rows = data.get("paws").get(mPaws[paw]);
            const std::vector<Vector3> offsets = readRows(rows, 1.0f);
            for (std::size_t i = 0; i < std::min(offsets.size(), move.frames); i++)
            {
                move.paws[i * mPaws.size() + paw] = { offsets[i], engine::toRadians((float)rows.at(i).at(3).getNumber()) };
                move.isPawBusy[paw] = move.isPawBusy[paw] || length(offsets[i]) > STILL;
            }
            const core::Data& down = data.get("down").get(mPaws[paw]);
            move.down.push_back({ (float)down.at(0).getNumber(), std::clamp((float)down.at(1).getNumber(1.0), 0.05f, 1.0f) });
        }
        move.isOnTop = !move.isLoop && std::none_of(move.isPawBusy.begin(), move.isPawBusy.end(), [](bool isBusy) { return isBusy; });
        for (const Vector3 place : move.places)
        {
            move.usualPlace += place / (float)move.frames;
        }
        const core::Data& events = data.get("events");
        for (std::size_t i = 0; i < events.getCount(); i++)
        {
            move.events.push_back({ events.getName(i), (float)events.at(i).getNumber() });
        }
        CORE_ASSERT(move.down.size() == mPaws.size());
        CORE_ASSERT(move.frames <= MOST_FRAMES);
        mMoves.push_back(std::move(move));
        return true;
    }

    core::Result<Moves> Moves::read(const core::Data& data)
    {
        const core::Data& all = data.get("moves");
        if (!all.isGroup() || all.getCount() == 0)
        {
            return core::Result<Moves>::failure("there are no movements in it");
        }
        if (data.get("version").getWhole(VERSION) > VERSION)
        {
            return core::Result<Moves>::failure("it was made by a newer version of the game");
        }
        Moves moves;
        moves.mHeight = std::max((float)data.get("height").getNumber(1.0), 0.001f);
        moves.mBones = getNames(all.at(0).get("bones"));
        moves.mPaws = getNames(all.at(0).get("paws"));
        for (std::size_t i = 0; i < all.getCount(); i++)
        {
            if (!moves.readMove(all.getName(i), all.at(i)))
            {
                return core::Result<Moves>::failure("\"" + all.getName(i) + "\" needs two frames or more, and the same bones and paws as the others");
            }
        }
        CORE_ASSERT(moves.getCount() == (int)all.getCount());
        return moves;
    }

    core::Result<Moves> loadMoves(const std::string& path)
    {
        const core::Result<core::Data> data = engine::readData(path);
        if (!data)
        {
            return core::Result<Moves>::failure(path + ": " + data.getError());
        }
        core::Result<Moves> moves = Moves::read(data.getValue());
        return moves ? std::move(moves) : core::Result<Moves>::failure(path + ": " + moves.getError());
    }
}
