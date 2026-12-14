#include <algorithm>
#include <cstdio>
#include <exception>
#include <filesystem>
#include <string>
#include <vector>

#include <engine/Audio.h>

#include "Sounds.h"

// Makes every sound and song, or only those named, then reports how they measure. --check only reports on the files
// already made, and --out <folder> uses another folder instead of app/assets.

namespace
{
    bool save(const std::filesystem::path& path, const std::vector<float>& samples, int rate, int channels)
    {
        const Wave wave = engine::makeWave(samples, rate, channels);
        const bool saved = ExportWave(wave, path.string().c_str());
        UnloadWave(wave);
        return saved;
    }

    // One list of samples for each speaker, or empty when there's no such file or it has another rate
    std::vector<std::vector<float>> load(const std::filesystem::path& path, int rate, int channels)
    {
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

    bool handleSound(const SoundRecipe& recipe, const std::filesystem::path& folder, bool checkOnly)
    {
        const std::filesystem::path path = folder / "sounds" / (recipe.name + ".wav");
        if (!checkOnly && !save(path, synth::finish(recipe.make(), recipe.style, recipe.loudness), synth::SOUND_RATE, 1))
        {
            std::printf("%-12s couldn't be written to %s\n", recipe.name.c_str(), path.string().c_str());
            return false;
        }
        const auto sides = load(path, synth::SOUND_RATE, 1);
        const synth::Report report = synth::check(sides.empty() ? std::vector<float>{} : sides[0], synth::SOUND_RATE, recipe.loudness);
        std::printf("%-12s %5.2f s  loudness %6.1f of %6.1f  peak %.2f  harsh %4.1f%%  sharp %4.1f%%  %s\n", recipe.name.c_str(), report.seconds,
                    report.loudness, recipe.loudness, report.peak, report.harsh * 100.0f, report.sharp * 100.0f, report.faults.c_str());
        return report.faults.empty();
    }

    bool handleSong(const SongRecipe& recipe, const std::filesystem::path& folder, bool checkOnly)
    {
        const std::filesystem::path path = folder / "music" / (recipe.name + ".qoa");
        const std::size_t loopStart = synth::getLoopStart(recipe.settings);
        if (!checkOnly)
        {
            const synth::Song song = synth::compose(recipe.write(), recipe.settings);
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
        }
        const auto sides = load(path, synth::SONG_RATE, 2);
        synth::Song song;
        if (!sides.empty())
        {
            song = { sides[0], sides[1], loopStart };
        }
        const synth::SongReport report = synth::check(song, recipe.settings.loudness);
        std::printf("%-12s %5.2f s  loudness %6.1f of %6.1f  peak %.2f  seam %.3f of %.3f  loop_from: %.5f  %s\n", recipe.name.c_str(), report.seconds,
                    report.loudness, recipe.settings.loudness, report.peak, report.seam, report.usualStep, song.loopSeconds(), report.faults.c_str());
        return report.faults.empty();
    }
}

int main(int argc, char** argv)
{
    std::filesystem::path folder = TEMPLATE_ASSETS_DIR;
    std::vector<std::string> names;
    bool checkOnly = false;
    for (int i = 1; i < argc; i++)
    {
        const std::string argument = argv[i];
        if (argument == "--check")
        {
            checkOnly = true;
        }
        else if (argument == "--out" && i + 1 < argc)
        {
            folder = argv[++i];
        }
        else
        {
            names.push_back(argument);
        }
    }

    SetTraceLogLevel(LOG_ERROR);
    int made = 0;
    int bad = 0;
    try
    {
        std::filesystem::create_directories(folder / "sounds");
        std::filesystem::create_directories(folder / "music");
        const auto isWanted = [&names](const std::string& name) { return names.empty() || std::find(names.begin(), names.end(), name) != names.end(); };
        for (const SoundRecipe& recipe : getSoundRecipes())
        {
            if (isWanted(recipe.name))
            {
                made++;
                bad += handleSound(recipe, folder, checkOnly) ? 0 : 1;
            }
        }
        for (const SongRecipe& recipe : getSongRecipes())
        {
            if (isWanted(recipe.name))
            {
                made++;
                bad += handleSong(recipe, folder, checkOnly) ? 0 : 1;
            }
        }
    }
    catch (const std::exception& error)
    {
        std::printf("Stopped: %s\n", error.what());
        return 1;
    }
    if (made == 0)
    {
        std::printf("Nothing has that name\n");
        return 1;
    }
    std::printf("%d in all, %d out of balance\n", made, bad);
    return bad == 0 ? 0 : 1;
}
