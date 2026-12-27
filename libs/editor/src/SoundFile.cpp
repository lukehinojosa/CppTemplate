#include <algorithm>
#include <array>
#include <bit>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <functional>
#include <map>
#include <optional>
#include <string_view>
#include <utility>

#include <core/Assert.h>
#include <core/Data.h>
#include <engine/Audio.h>
#include <engine/FileChoices.h>
#include <engine/Storage.h>

#include "Files.h"
#include "editor/SoundMix.h"

// Sounds as files. A .wav is made of named parts, and one of our own keeps the tracks.
namespace editor
{
    using core::Data;

    namespace
    {
        constexpr std::string_view TRACKS = "tmix";
        constexpr float LOUDEST = 32767.0f;
        constexpr std::size_t MOST = std::size_t{ 1 } << 30; // Frames in a file, so that sums of them can't go wrong

        template<typename T> void append(std::string& text, T value)
        {
            for (std::size_t i = 0; i < sizeof(T); i++)
            {
                text += (char)((std::uint64_t)value >> (i * 8) & 0xFF);
            }
        }

        std::uint64_t readNumber(std::string_view text, std::size_t at, std::size_t size)
        {
            std::uint64_t value = 0;
            CORE_ASSERT(size <= sizeof(value));
            for (std::size_t i = 0; i < size && at + i < text.size(); i++)
            {
                value |= (std::uint64_t)(unsigned char)text[at + i] << (i * 8);
            }
            return value;
        }

        // Changes whenever anything in it does
        std::uint64_t sum(std::string_view text)
        {
            std::uint64_t value = 14695981039346656037ULL;
            std::for_each(text.begin(), text.end(), [&value](char letter) { value = (value ^ (unsigned char)letter) * 1099511628211ULL; });
            return value;
        }

        void appendPart(std::string& file, std::string_view name, const std::string& contents)
        {
            CORE_ASSERT(name.size() == 4);
            file += name;
            append(file, (std::uint32_t)contents.size());
            file += contents;
            contents.size() % 2 != 0 ? file += '\0' : file;
        }

        // Each frame's sides one after another
        std::string pack(const synth::Sides& sides, std::size_t from, std::size_t count, float scale)
        {
            std::string packed;
            packed.reserve(count * sides.size() * 2);
            CORE_ASSERT(scale > 0.0f && from + count <= sides.front().size());
            for (std::size_t i = from; i < from + count; i++)
            {
                for (const std::vector<float>& side : sides)
                {
                    append(packed, (std::int16_t)std::lround(std::clamp(side[i] / scale, -1.0f, 1.0f) * LOUDEST));
                }
            }
            return packed;
        }

        synth::Sides unpack(std::string_view packed, std::size_t sides, float scale)
        {
            CORE_ASSERT(sides > 0);
            const std::size_t count = packed.size() / 2 / sides;
            synth::Sides out(sides, std::vector<float>(count));
            for (std::size_t i = 0; i < count * sides; i++)
            {
                out[i % sides][i / sides] = (float)(std::int16_t)readNumber(packed, i * 2, 2) / LOUDEST * scale;
            }
            CORE_ASSERT(!out.empty());
            return out;
        }

        // The parts of a .wav
        struct Wave
        {
            std::map<std::string, std::string_view, std::less<>> parts;

            static Wave read(std::string_view file)
            {
                Wave wave;
                std::size_t at = 12;
                const bool isWave = file.starts_with("RIFF") && file.substr(std::min<std::size_t>(8, file.size())).starts_with("WAVE");
                // Bounded: each part takes at least eight letters off what's left
                while (isWave && at + 8 <= file.size())
                {
                    const std::size_t size = std::min((std::size_t)readNumber(file, at + 4, 4), file.size() - at - 8);
                    wave.parts.emplace(std::string(file.substr(at, 4)), file.substr(at + 8, size));
                    at += 8 + size + size % 2;
                }
                CORE_ASSERT(isWave || wave.parts.empty());
                return wave;
            }
            std::string_view find(std::string_view name) const
            {
                const auto it = parts.find(name);
                return it != parts.end() ? it->second : std::string_view();
            }
        };

        // One sample from what the file has it as, or nothing for a kind that isn't known here
        std::optional<float> readSample(std::string_view data, std::size_t at, int kind, int bits)
        {
            CORE_ASSERT(bits >= 0);
            const std::uint64_t whole = readNumber(data, at, (std::size_t)bits / 8);
            if (kind == 3 && bits == 32)
            {
                const float value = std::bit_cast<float>((std::uint32_t)whole);
                return std::isfinite(value) ? value : 0.0f;
            }
            if (kind != 1)
            {
                return {};
            }
            switch (bits)
            {
            case 8: return ((float)whole - 128.0f) / 128.0f;
            case 16: return (float)(std::int16_t)whole / LOUDEST;
            case 24: return (float)((std::int32_t)((std::uint32_t)whole << 8) >> 8) / 8388608.0f;
            case 32: return (float)((double)(std::int32_t)whole / 2147483648.0);
            default: return {};
            }
        }

        // The sound itself, whatever it was saved with
        synth::Sides readSides(const Wave& wave, int& rate)
        {
            const std::string_view about = wave.find("fmt ");
            const std::string_view data = wave.find("data");
            const int named = (int)readNumber(about, 0, 2);
            const int kind = named == 0xFFFE ? (int)readNumber(about, 24, 2) : named;
            const std::size_t channels = readNumber(about, 2, 2);
            const int bits = (int)readNumber(about, 14, 2);
            const std::size_t wide = channels * (std::size_t)bits / 8;
            rate = (int)readNumber(about, 4, 4);
            if (about.size() < 16 || wide == 0 || rate <= 0 || rate > 768000 || !readSample(data, 0, kind, bits).has_value())
            {
                return {};
            }
            synth::Sides sides(std::min<std::size_t>(channels, 2), std::vector<float>(data.size() / wide));
            for (std::size_t s = 0; s < sides.size(); s++)
            {
                for (std::size_t i = 0; i < sides[s].size(); i++)
                {
                    sides[s][i] = readSample(data, i * wide + s * (std::size_t)bits / 8, kind, bits).value_or(0.0f);
                }
            }
            CORE_ASSERT(sides.size() <= 2);
            CORE_ASSERT(rate > 0);
            return sides;
        }

        SoundMix makePlain(synth::Sides sides, int rate, const std::string& name)
        {
            SoundMix mix;
            mix.rate = rate;
            mix.tracks.push_back({ .name = name });
            CORE_ASSERT(rate > 0);
            SoundMix::put(mix.tracks.front(), 0, std::move(sides));
            return mix;
        }

        std::size_t readCount(const Data& data, const char* pName)
        {
            return (std::size_t)std::clamp<std::int64_t>(data.get(pName).getWhole(), 0, (std::int64_t)MOST);
        }
    }

    // What the tracks are made of, only as much of each recording as they use
    static std::string writeTracks(const SoundMix& mix, std::string_view heard)
    {
        struct Used
        {
            std::size_t from = MOST;
            std::size_t to = 0;
        };
        std::vector<std::pair<const SoundMix::Samples*, Used>> all;
        const auto find = [&all](const SoundMix::Samples* pSamples)
        {
            const auto it = std::find_if(all.begin(), all.end(), [pSamples](const std::pair<const SoundMix::Samples*, Used>& each) { return each.first == pSamples; });
            return it != all.end() ? it : all.insert(all.end(), { pSamples, Used() });
        };
        for (const SoundMix::Track& track : mix.tracks)
        {
            for (const SoundMix::Clip& clip : track.clips)
            {
                Used& used = find(clip.pSamples.get())->second;
                used = { std::min(used.from, clip.from), std::max(used.to, clip.from + clip.count) };
            }
        }
        Data about = Data::makeGroup();
        about.set("gain", mix.gain);
        for (const SoundMix::Track& track : mix.tracks)
        {
            Data shown = Data::makeGroup();
            shown.set("name", track.name);
            shown.set("gain", track.gain);
            shown.set("side", track.side);
            shown.set("muted", track.isMuted);
            Data clips = Data::makeList();
            for (const SoundMix::Clip& clip : track.clips)
            {
                const auto it = find(clip.pSamples.get());
                Data each = Data::makeGroup();
                const std::array<std::pair<const char*, std::size_t>, 6> counts = { { { "samples", (std::size_t)(it - all.begin()) }, { "from", clip.from - it->second.from }, { "count", clip.count }, { "at", clip.at }, { "in", clip.fadeIn }, { "out", clip.fadeOut } } };
                std::for_each(counts.begin(), counts.end(), [&each](const std::pair<const char*, std::size_t>& count) { each.set(count.first, (std::int64_t)count.second); });
                clips.add(std::move(each));
            }
            shown.set("clips", std::move(clips));
            about["tracks"].add(std::move(shown));
        }
        std::string packed;
        for (const std::pair<const SoundMix::Samples*, Used>& each : all)
        {
            const synth::Sides& sides = each.first->getSides();
            const float scale = std::max(synth::findPeak(sides), 1.0f); // Some are louder than a file could have, until they're turned down
            Data shown = Data::makeGroup();
            shown.set("sides", (int)sides.size());
            shown.set("count", (std::int64_t)(each.second.to - each.second.from));
            shown.set("scale", scale);
            about["samples"].add(std::move(shown));
            packed += pack(sides, each.second.from, each.second.to - each.second.from, scale);
        }
        const std::string text = about.write(false);
        std::string part;
        append(part, sum(heard));
        append(part, (std::uint32_t)text.size());
        CORE_ASSERT(part.size() == 12);
        return part + text + packed;
    }

    static std::optional<SoundMix::Track> readTrack(const Data& data, const std::vector<std::shared_ptr<const SoundMix::Samples>>& all)
    {
        SoundMix::Track track{ .name = data.get("name").getText("Track"), .gain = std::clamp((float)data.get("gain").getNumber(1.0), 0.0f, 100.0f), .side = std::clamp((float)data.get("side").getNumber(), -1.0f, 1.0f), .isMuted = data.get("muted").getFlag() };
        const Data& clips = data.get("clips");
        for (std::size_t i = 0; i < clips.getCount(); i++)
        {
            const Data& each = clips.at(i);
            const std::size_t index = readCount(each, "samples");
            SoundMix::Clip clip{ .from = readCount(each, "from"), .count = readCount(each, "count"), .at = readCount(each, "at"), .fadeIn = readCount(each, "in"), .fadeOut = readCount(each, "out") };
            if (index >= all.size() || clip.count == 0 || clip.from + clip.count > all[index]->countFrames() || clip.at < track.getEnd() || clip.fadeIn + clip.fadeOut > clip.count)
            {
                return {};
            }
            clip.pSamples = all[index];
            track.clips.push_back(std::move(clip));
        }
        CORE_ASSERT(track.clips.size() == clips.getCount());
        return track;
    }

    // Nothing when there are none, or another program has changed the sound since
    static std::optional<SoundMix> readTracks(const Wave& wave, int rate)
    {
        const std::string_view part = wave.find(TRACKS);
        const std::size_t length = readNumber(part, 8, 4);
        if (part.size() < 12 || length > part.size() - 12 || readNumber(part, 0, 8) != sum(wave.find("data")))
        {
            return {};
        }
        const core::Result<Data> read = Data::read(part.substr(12, length));
        if (!read.isOk())
        {
            return {};
        }
        const Data& about = read.getValue();
        std::string_view packed = part.substr(12 + length);
        std::vector<std::shared_ptr<const SoundMix::Samples>> all;
        for (std::size_t i = 0; i < about.get("samples").getCount(); i++)
        {
            const Data& each = about.get("samples").at(i);
            const std::size_t sides = each.get("sides").getWhole() == 2 ? 2 : 1;
            const std::size_t size = readCount(each, "count") * sides * 2;
            if (size == 0 || size > packed.size())
            {
                return {};
            }
            all.push_back(std::make_shared<SoundMix::Samples>(unpack(packed.substr(0, size), sides, std::max((float)each.get("scale").getNumber(1.0), 1.0f))));
            packed.remove_prefix(size);
        }
        SoundMix mix;
        mix.rate = rate;
        mix.gain = std::clamp((float)about.get("gain").getNumber(1.0), 0.0f, 100.0f);
        for (std::size_t i = 0; i < about.get("tracks").getCount(); i++)
        {
            std::optional<SoundMix::Track> track = readTrack(about.get("tracks").at(i), all);
            if (!track.has_value())
            {
                return {};
            }
            mix.tracks.push_back(std::move(*track));
        }
        CORE_ASSERT(mix.rate > 0);
        return mix.tracks.empty() ? std::nullopt : std::optional<SoundMix>(std::move(mix));
    }

    core::Result<SoundMix> SoundMix::load(const std::string& path)
    {
        using Loaded = core::Result<SoundMix>;
        const std::string file = canSave(path) ? readWhole(path) : std::string();
        const Wave wave = Wave::read(file);
        const float loudness = engine::FileChoices::read(path).loudness;
        const std::size_t name = path.find_last_of("/\\") + 1; // Nought when there's no folder
        const std::string stem = path.substr(name, path.rfind('.') - name);
        int rate = 0;
        synth::Sides sides = readSides(wave, rate);
        if (sides.empty()) // Something that only the engine's own reader knows, which sees to how loud it is as well
        {
            const engine::SoundData sound = engine::readSound(path);
            if (sound.isEmpty() || sound.sampleRate <= 0)
            {
                return Loaded::failure("it isn't a sound that can be read here");
            }
            sides.assign((std::size_t)std::clamp(sound.channels, 1, 2), std::vector<float>(sound.countFrames()));
            for (std::size_t i = 0; i < sound.countFrames() * sides.size(); i++)
            {
                const std::size_t frame = i / sides.size();
                sides[i % sides.size()][frame] = (float)sound.samples[frame * (std::size_t)sound.channels + i % sides.size()] / LOUDEST;
            }
            return makePlain(std::move(sides), sound.sampleRate, stem);
        }
        std::optional<SoundMix> tracks = readTracks(wave, rate);
        SoundMix mix = tracks.has_value() ? std::move(*tracks) : makePlain(std::move(sides), rate, stem);
        mix.gain *= loudness;
        CORE_ASSERT(!mix.tracks.empty());
        return mix;
    }

    core::Result<bool> SoundMix::save(const std::string& path) const
    {
        using Saved = core::Result<bool>;
        synth::Sides sides = render(Hearing::ALL);
        const std::size_t frames = std::max<std::size_t>(sides.front().size(), 1); // As one with nothing in it isn't a sound to other programs
        std::for_each(sides.begin(), sides.end(), [frames](std::vector<float>& side) { side.resize(frames, 0.0f); });
        if (!canSave(path) || tracks.empty())
        {
            return Saved::failure(tracks.empty() ? "it has no tracks" : "only a .wav can be saved here");
        }
        std::string about;
        append(about, (std::uint16_t)1);
        append(about, (std::uint16_t)sides.size());
        append(about, (std::uint32_t)rate);
        append(about, (std::uint32_t)((std::size_t)rate * sides.size() * 2));
        append(about, (std::uint16_t)(sides.size() * 2));
        append(about, (std::uint16_t)16);
        const std::string heard = pack(sides, 0, frames, 1.0f);
        std::string parts = "WAVE";
        appendPart(parts, "fmt ", about);
        appendPart(parts, "data", heard);
        if (!isPlain() || countFrames() == 0)
        {
            appendPart(parts, TRACKS, writeTracks(*this, heard));
        }
        CORE_ASSERT(about.size() == 16);
        std::string file;
        appendPart(file, "RIFF", parts);
        return engine::writeText(path, file) ? Saved(true) : Saved::failure("couldn't write " + path);
    }
}
