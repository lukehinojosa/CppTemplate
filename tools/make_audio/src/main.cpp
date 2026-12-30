#include <algorithm>
#include <cmath>
#include <cstdio>
#include <filesystem>
#include <string>
#include <system_error>
#include <vector>

#include <raylib.h>

#include <engine/Audio.h>
#include <synth/Change.h>

#include "Sounds.h"
#include "core/Assert.h"

// Makes every sound, song and piece, or only those named, then reports how they measure. --check only reports on the files
// already made, and --out <folder> uses another folder instead of app/assets.

namespace
{
    enum class Mode
    {
        MAKE,
        CHECK // Only report on the files already made
    };

    struct Options
    {
        std::filesystem::path folder = TEMPLATE_ASSETS_DIR;
        std::vector<std::string> names; // Everything, when empty
        Mode mode = Mode::MAKE;

        [[nodiscard]] bool wants(const std::string& name) const
        {
            return names.empty() || std::find(names.begin(), names.end(), name) != names.end();
        }
    };

    [[nodiscard]] bool save(const std::filesystem::path& path, const std::vector<float>& samples, int rate, int channels)
    {
        if (!CORE_ASSERT(rate > 0) || !CORE_ASSERT(channels > 0 && samples.size() % (std::size_t)channels == 0))
        {
            return false;
        }
        engine::SoundData sound = engine::makeSound(samples, rate, channels);
        CORE_ASSERT(!sound.isEmpty());
        const Wave wave = { (unsigned int)sound.countFrames(), (unsigned int)rate, 16, (unsigned int)channels, sound.samples.data() };
        return ExportWave(wave, path.string().c_str());
    }

    // One list of samples for each speaker, or empty when there's no such file or it has another rate
    std::vector<std::vector<float>> load(const std::filesystem::path& path, int rate, int channels)
    {
        if (!CORE_ASSERT(rate > 0) || !CORE_ASSERT(channels > 0))
        {
            return {};
        }

        std::vector<std::vector<float>> sides;
        Wave wave = LoadWave(path.string().c_str());
        if (wave.data != nullptr && (int)wave.sampleRate == rate && (int)wave.channels == channels)
        {
            float* pSamples = LoadWaveSamples(wave);
            sides.resize((std::size_t)channels);
            for (std::size_t i = 0; i < (std::size_t)wave.frameCount * (std::size_t)channels; i++)
            {
                sides[i % (std::size_t)channels].push_back(pSamples[i]);
            }
            UnloadWaveSamples(pSamples);
        }
        UnloadWave(wave);
        return sides;
    }

    [[nodiscard]] bool handleSound(const SoundRecipe& recipe, const std::filesystem::path& folder, Mode mode)
    {
        if (!CORE_ASSERT(recipe.make != nullptr) || !CORE_ASSERT(!recipe.name.empty()))
        {
            return false;
        }

        const std::filesystem::path path = folder / "sounds" / (recipe.name + ".wav");
        if (mode == Mode::MAKE && !save(path, synth::finish(recipe.make(), recipe.style, recipe.loudness), synth::SOUND_RATE, 1))
        {
            std::printf("%-12s couldn't be written to %s\n", recipe.name.c_str(), path.string().c_str());
            return false;
        }
        const std::vector<std::vector<float>> sides = load(path, synth::SOUND_RATE, 1);
        const synth::Report report = synth::check(sides.empty() ? std::vector<float>{} : sides[0], synth::SOUND_RATE, recipe.loudness);
        std::printf("%-12s %5.2f s  loudness %6.1f of %6.1f  peak %.2f  harsh %4.1f%%  sharp %4.1f%%  %s\n", recipe.name.c_str(),
                    report.seconds, report.loudness, recipe.loudness, report.peak, report.harsh * 100.0f, report.sharp * 100.0f,
                    report.faults.c_str());
        CORE_ASSERT(report.seconds >= 0.0f);
        CORE_ASSERT(report.peak >= 0.0f);
        return report.faults.empty();
    }

    [[nodiscard]] bool makeSong(const SongRecipe& recipe, const std::filesystem::path& path)
    {
        if (!CORE_ASSERT(recipe.write != nullptr) || !CORE_ASSERT(!recipe.name.empty()))
        {
            return false;
        }

        core::Result<synth::Song> composed = synth::compose(recipe.write(), recipe.settings);
        if (!composed)
        {
            std::printf("%-12s %s\n", recipe.name.c_str(), composed.getError().c_str());
            return false;
        }
        const synth::Song song = composed.takeValue();
        CORE_ASSERT(song.left.size() == song.right.size());
        std::vector<float> samples;
        samples.reserve(song.left.size() * 2);
        for (std::size_t i = 0; i < song.left.size(); i++)
        {
            samples.push_back(song.left[i]);
            samples.push_back(song.right[i]);
        }
        if (!save(path, samples, synth::SONG_RATE, 2))
        {
            std::printf("%-12s couldn't be written to %s\n", recipe.name.c_str(), path.string().c_str());
            return false;
        }
        return true;
    }

    [[nodiscard]] bool handleSong(const SongRecipe& recipe, const std::filesystem::path& folder, Mode mode)
    {
        if (!CORE_ASSERT(!recipe.name.empty()))
        {
            return false;
        }

        const std::filesystem::path path = folder / "music" / (recipe.name + ".qoa");
        const std::size_t loopStart = synth::getLoopStart(recipe.settings);
        if (mode == Mode::MAKE && !makeSong(recipe, path))
        {
            return false;
        }
        const std::vector<std::vector<float>> sides = load(path, synth::SONG_RATE, 2);
        synth::Song song;
        if (!sides.empty())
        {
            song = { sides[0], sides[1], loopStart };
        }
        const synth::SongReport report = synth::check(song, recipe.settings.loudness);
        std::printf("%-12s %5.2f s  loudness %6.1f of %6.1f  peak %.2f  seam %.3f of %.3f  loop_from: %.5f  %s\n", recipe.name.c_str(),
                    report.seconds, report.loudness, recipe.settings.loudness, report.peak, report.seam, report.usualStep,
                    song.loopSeconds(), report.faults.c_str());
        CORE_ASSERT(report.seconds >= 0.0f);
        CORE_ASSERT(report.peak >= 0.0f);
        return report.faults.empty();
    }

    [[nodiscard]] bool makePiece(const PieceRecipe& recipe, const std::filesystem::path& path)
    {
        core::Result<synth::Stereo> played = synth::composePiece(recipe.piece);
        if (!played)
        {
            std::printf("%s\n", played.getError().c_str());
            return false;
        }
        const synth::Finished made = synth::finishWide(played.takeValue(), recipe.loudness, recipe.piece.isLoop ? synth::Ending::LOOP : synth::Ending::FADE);
        CORE_ASSERT(!made.samples.empty());
        CORE_ASSERT(made.channels == 1 || made.channels == 2);
        // Both sides are written even when they're the same, so it reads back like any other
        std::vector<float> samples;
        samples.reserve(made.samples.size() * 2 / (std::size_t)made.channels);
        for (std::size_t i = 0; i < made.samples.size(); i++)
        {
            samples.insert(samples.end(), made.channels == 1 ? 2 : 1, made.samples[i]);
        }
        if (!save(path, samples, synth::RATE, 2))
        {
            std::printf("%-12s couldn't be written to %s\n", recipe.piece.name.c_str(), path.string().c_str());
            return false;
        }
        return true;
    }

    [[nodiscard]] bool handlePiece(const PieceRecipe& recipe, const std::filesystem::path& folder, Mode mode)
    {
        const std::string& name = recipe.piece.name;
        if (!CORE_ASSERT(!name.empty()) || !CORE_ASSERT(std::isfinite(recipe.loudness)))
        {
            return false;
        }
        const std::filesystem::path path = folder / "music" / (name + ".qoa");
        if (mode == Mode::MAKE && !makePiece(recipe, path))
        {
            return false;
        }
        const std::vector<std::vector<float>> sides = load(path, synth::RATE, 2);
        if (sides.empty() || sides[0].empty())
        {
            std::printf("%-12s can't be read from %s\n", name.c_str(), path.string().c_str());
            return false;
        }
        synth::Stereo sound;
        sound.left.samples = sides[0];
        sound.right.samples = sides[1];
        const float loudness = synth::loudnessOf(sound);
        const float peak = std::max(synth::findPeak({ sides[0] }), synth::findPeak({ sides[1] }));
        const float jump = recipe.piece.isLoop ? std::abs(sides[0].front() - sides[0].back()) : std::max(std::abs(sides[0].front()), std::abs(sides[0].back()));
        CORE_ASSERT(sides.size() == 2);
        CORE_ASSERT(peak >= 0.0f);
        std::string faults;
        faults += std::abs(loudness - recipe.loudness) > 1.0f ? "loudness " : "";
        faults += peak > synth::PEAK_LIMIT + 0.03f ? "peak " : "";
        faults += jump > 0.05f ? "click " : "";
        std::printf("%-12s %5.2f s  loudness %6.1f of %6.1f  peak %.2f  seam %.3f  %s\n", name.c_str(), sound.seconds(), loudness, recipe.loudness, peak, jump, faults.c_str());
        return faults.empty();
    }

    Options readOptions(int argc, char** argv)
    {
        CORE_ASSERT(argc >= 0);
        Options options;
        for (int i = 1; i < argc; i++)
        {
            CORE_ASSERT(argv[i] != nullptr);
            const std::string argument = argv[i];
            if (argument == "--check")
            {
                options.mode = Mode::CHECK;
            }
            else if (argument == "--out" && i + 1 < argc)
            {
                i++;
                options.folder = argv[i];
            }
            else
            {
                options.names.push_back(argument);
            }
        }
        return options;
    }

    [[nodiscard]] bool makeFolder(const std::filesystem::path& folder)
    {
        if (!CORE_ASSERT(!folder.empty()))
        {
            return false;
        }
        std::error_code error;
        std::filesystem::create_directories(folder, error);
        if (error)
        {
            std::printf("Couldn't make %s: %s\n", folder.string().c_str(), error.message().c_str());
            return false;
        }
        return true;
    }
}

int main(int argc, char** argv)
{
    const Options options = readOptions(argc, argv);
    SetTraceLogLevel(LOG_ERROR);
    if (!makeFolder(options.folder / "sounds") || !makeFolder(options.folder / "music"))
    {
        return 1;
    }

    int made = 0;
    int bad = 0;
    for (const SoundRecipe& recipe : getSoundRecipes())
    {
        if (options.wants(recipe.name))
        {
            made++;
            bad += handleSound(recipe, options.folder, options.mode) ? 0 : 1;
        }
    }
    for (const SongRecipe& recipe : getSongRecipes())
    {
        if (options.wants(recipe.name))
        {
            made++;
            bad += handleSong(recipe, options.folder, options.mode) ? 0 : 1;
        }
    }
    for (const PieceRecipe& recipe : getPieceRecipes())
    {
        if (options.wants(recipe.piece.name) && (!recipe.isExample || !options.names.empty()))
        {
            made++;
            bad += handlePiece(recipe, options.folder, options.mode) ? 0 : 1;
        }
    }
    CORE_ASSERT(bad <= made);
    if (made == 0)
    {
        std::printf("Nothing has that name\n");
        return 1;
    }
    std::printf("%d in all, %d out of balance\n", made, bad);
    return bad == 0 ? 0 : 1;
}
