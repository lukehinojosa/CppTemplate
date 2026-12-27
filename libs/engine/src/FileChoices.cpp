#include "engine/FileChoices.h"

#include <algorithm>
#include <array>
#include <utility>

#include <raylib.h>

#include "core/Assert.h"
#include "engine/Storage.h"
#include "engine/Tools.h"

namespace engine
{
    namespace
    {
        void readChanges(const core::Data& data, FileChoices& choices)
        {
            const core::Data& surfaces = data.get("surfaces");
            for (std::size_t i = 0; i < surfaces.getCount(); i++)
            {
                choices.surfaces.push_back(SurfaceChoices::read(surfaces.at(i)));
            }
            const core::Data& moves = data.get("moves");
            for (std::size_t i = 0; i < moves.getCount(); i++)
            {
                choices.moves.push_back(MoveChoices::read(moves.at(i)));
            }
            const core::Data& movesFrom = data.get("moves_from");
            for (std::size_t i = 0; i < movesFrom.getCount(); i++)
            {
                choices.movesFrom.push_back(movesFrom.at(i).getText());
            }
            CORE_ASSERT(choices.surfaces.size() == surfaces.getCount());
            CORE_ASSERT(choices.moves.size() == moves.getCount());
        }

        // Only what's there, so the file stays short
        void writeList(core::Data& data, const std::string& name, core::Data list)
        {
            CORE_ASSERT(list.isList());
            if (list.getCount() > 0)
            {
                data.set(name, std::move(list));
            }
        }

        void writeChanges(const FileChoices& choices, core::Data& data)
        {
            core::Data surfaces = core::Data::makeList();
            for (const SurfaceChoices& surface : choices.surfaces)
            {
                if (!surface.isUsual())
                {
                    surfaces.add(surface.write());
                }
            }
            core::Data moves = core::Data::makeList();
            for (const MoveChoices& move : choices.moves)
            {
                if (!move.isUsual())
                {
                    moves.add(move.write());
                }
            }
            core::Data movesFrom = core::Data::makeList();
            for (const std::string& path : choices.movesFrom)
            {
                movesFrom.add(path);
            }
            CORE_ASSERT(surfaces.getCount() <= choices.surfaces.size());
            writeList(data, "surfaces", std::move(surfaces));
            writeList(data, "moves", std::move(moves));
            writeList(data, "moves_from", std::move(movesFrom));
        }
    }

    FeelChoices FeelChoices::read(const core::Data& data)
    {
        const auto readOne = [&data](const char* pName, double least, double most) { return data.has(pName) ? std::optional<float>((float)std::clamp(data.get(pName).getNumber(), least, most)) : std::nullopt; };
        FeelChoices feel;
        feel.walkSpeed = readOne("walks", 0.0, 100.0);
        feel.jumpHeight = readOne("jumps", 0.0, 1000.0);
        feel.gravity = readOne("falls", 0.1, 1000.0);
        CORE_ASSERT(feel.isUsual() || !data.isNothing());
        return feel;
    }

    core::Data FeelChoices::write() const
    {
        core::Data data = core::Data::makeGroup();
        using Named = std::pair<const char*, std::optional<float>>;
        for (const Named& value : { Named("walks", walkSpeed), Named("jumps", jumpHeight), Named("falls", gravity) })
        {
            if (value.second.has_value())
            {
                data.set(value.first, *value.second);
            }
        }
        CORE_ASSERT(isUsual() == (data.getCount() == 0));
        return data;
    }

    FileChoices FileChoices::read(const std::string& path)
    {
        const std::string file = findFile(path);
        CORE_ASSERT(!path.empty());
        if (!FileExists(file.c_str()))
        {
            return {};
        }
        const core::Result<core::Data> data = readData(file);
        if (!data.isOk())
        {
            logWarning("FILES: %s can't be read, so %s is as it usually would be: %s", file.c_str(), path.c_str(), data.getError().c_str());
            return {};
        }
        return readFrom(data.getValue());
    }

    FileChoices FileChoices::readFrom(const core::Data& data)
    {
        constexpr double LARGEST = 1.0e6;
        FileChoices choices;
        const core::Data& kinds = data.get("kinds");
        for (std::size_t i = 0; i < kinds.getCount(); i++)
        {
            choices.kinds.push_back(kinds.at(i).getText());
        }
        choices.view = data.get("view").getText();
        if (data.has("smooth"))
        {
            choices.isSmooth = data.get("smooth").getFlag();
        }
        choices.frameWidth = (int)std::clamp(data.get("frame_width").getNumber(), 0.0, LARGEST);
        choices.frameHeight = (int)std::clamp(data.get("frame_height").getNumber(), 0.0, LARGEST);
        choices.framesPerSecond = (float)std::clamp(data.get("frames_per_second").getNumber(10.0), 0.01, 1000.0);
        choices.isByRow = data.get("by_row").getFlag();
        choices.tiles = TileChoices::read(data.get("tiles"));
        choices.pixelsPerMetre = (float)std::clamp(data.get("pixels_per_metre").getNumber(), 0.0, LARGEST);
        choices.scale = (float)std::clamp(data.get("scale").getNumber(1.0), 1.0 / LARGEST, LARGEST);
        choices.loudness = (float)std::clamp(data.get("loudness").getNumber(1.0), 0.0, 100.0);
        readChanges(data, choices);
        choices.body = data.get("body").getText();
        choices.feel = FeelChoices::read(data.get("feel"));
        choices.preparedFrom = data.get("prepared_from").getText();
        CORE_ASSERT(choices.scale > 0.0f);
        CORE_ASSERT(choices.framesPerSecond > 0.0f);
        return choices;
    }

    core::Data FileChoices::write() const
    {
        const FileChoices usual;
        core::Data data = core::Data::makeGroup();
        core::Data list = core::Data::makeList();
        for (const std::string& kind : kinds)
        {
            CORE_ASSERT(!kind.empty());
            list.add(kind);
        }
        data.set("kinds", std::move(list));
        data.set("view", view);
        if (isSmooth.has_value())
        {
            data.set("smooth", *isSmooth);
        }
        if (isCut())
        {
            data.set("frame_width", frameWidth);
            data.set("frame_height", frameHeight);
            data.set("frames_per_second", framesPerSecond);
        }
        if (isByRow && isCut())
        {
            data.set("by_row", true);
        }
        if (tiles.isAny())
        {
            data.set("tiles", tiles.write());
        }
        if (pixelsPerMetre > 0.0f)
        {
            data.set("pixels_per_metre", pixelsPerMetre);
        }
        if (scale != usual.scale)
        {
            data.set("scale", scale);
        }
        if (loudness != usual.loudness)
        {
            data.set("loudness", loudness);
        }
        writeChanges(*this, data);
        if (!body.empty())
        {
            data.set("body", body);
        }
        if (!feel.isUsual())
        {
            data.set("feel", feel.write());
        }
        if (!preparedFrom.empty())
        {
            data.set("prepared_from", preparedFrom);
        }
        CORE_ASSERT(data.isGroup());
        return data;
    }

    Smoothing FileChoices::getSmoothing(Smoothing usual) const
    {
        const bool isSame = !isSmooth.has_value() || *isSmooth == (usual != Smoothing::NONE);
        return isSame ? usual : *isSmooth ? Smoothing::SMOOTH : Smoothing::NONE;
    }

    bool FileChoices::needsPreparing(std::string_view path)
    {
        constexpr std::array<std::string_view, 2> ENDINGS = { ".blend", ".fbx" };
        return std::any_of(ENDINGS.begin(), ENDINGS.end(), [path](std::string_view ending) { return path.ends_with(ending); });
    }

    std::string FileChoices::findReadable(const std::string& path)
    {
        return needsPreparing(path) ? path + ".glb" : path;
    }

    const SurfaceChoices* FileChoices::findSurface(const std::string& name) const
    {
        const auto it = std::find_if(surfaces.begin(), surfaces.end(), [&name](const SurfaceChoices& each) { return each.name == name; });
        CORE_ASSERT(!name.empty());
        return it != surfaces.end() ? &*it : nullptr;
    }

    const MoveChoices* FileChoices::findMove(const std::string& from) const
    {
        const auto it = std::find_if(moves.begin(), moves.end(), [&from](const MoveChoices& each) { return each.from == from; });
        CORE_ASSERT(!from.empty());
        return it != moves.end() ? &*it : nullptr;
    }

    SurfaceChoices& FileChoices::changeSurface(const std::string& name)
    {
        const auto it = std::find_if(surfaces.begin(), surfaces.end(), [&name](const SurfaceChoices& each) { return each.name == name; });
        CORE_ASSERT(!name.empty());
        return it != surfaces.end() ? *it : surfaces.emplace_back(SurfaceChoices{ .name = name });
    }

    MoveChoices& FileChoices::changeMove(const std::string& from)
    {
        const auto it = std::find_if(moves.begin(), moves.end(), [&from](const MoveChoices& each) { return each.from == from; });
        CORE_ASSERT(!from.empty());
        return it != moves.end() ? *it : moves.emplace_back(MoveChoices{ .from = from });
    }
}
