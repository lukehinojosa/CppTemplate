#include "Patch.h"

#include <algorithm>
#include <array>
#include <utility>

#include <core/Assert.h>

#include "music/Sounds.h"

namespace music
{
    namespace
    {
        using Kind = Patch::Kind;

        constexpr std::array<SoundKind, 34> SOUNDS = { {
            { "piano", "Piano", "Keys", "A grand piano. It goes with everything.", 28, 100 },
            { "electric piano", "Electric Piano", "Keys", "Soft and round, for calm places and lo-fi", 36, 88 },
            { "harpsichord", "Harpsichord", "Keys", "Old palaces and riddles", 36, 86 },
            { "organ", "Organ", "Keys", "Churches, or a villain's first scene", 36, 90 },
            { "music box", "Music Box", "Keys", "Small, sweet and a little sad", 60, 96 },
            { "strings", "Strings", "Strings", "Many violins and cellos, for something great", 36, 90 },
            { "violin", "Violin", "Strings", "One alone, for a tune that sings", 55, 96 },
            { "cello", "Cello", "Strings", "One alone, low and warm", 36, 72 },
            { "short strings", "Short Strings", "Strings", "The same many, plucked, for sneaking", 40, 90 },
            { "harp", "Harp", "Strings", "Water, dreams and magic", 36, 96 },
            { "guitar", "Guitar", "Strings", "By a campfire", 40, 84 },
            { "electric guitar", "Electric Guitar", "Strings", "Loud and rough, for fights", 36, 84 },
            { "bass", "Bass", "Bass", "A bass guitar", 28, 55 },
            { "deep bass", "Deep Bass", "Bass", "More felt than heard", 24, 48 },
            { "synth bass", "Synth Bass", "Bass", "Biting, for machines and night drives", 24, 55 },
            { "flute", "Flute", "Wind", "Birds, woods and morning", 60, 96 },
            { "clarinet", "Clarinet", "Wind", "Warm and a little funny", 50, 88 },
            { "pan pipes", "Pan Pipes", "Wind", "Mountains and far away", 60, 92 },
            { "brass", "Brass", "Wind", "Trumpets, for heroes and winning", 48, 84 },
            { "horns", "Horns", "Wind", "Lower and rounder, for a wide view", 40, 74 },
            { "choir", "Choir", "Voices", "Many voices, for something holy or huge", 43, 84 },
            { "marimba", "Marimba", "Struck", "Wooden bars, for islands and puzzles", 45, 96 },
            { "vibraphone", "Vibraphone", "Struck", "Metal bars that shimmer", 53, 89 },
            { "glockenspiel", "Glockenspiel", "Struck", "Tiny and bright, for stars and snow", 72, 108 },
            { "bells", "Bells", "Struck", "A church's, for time and warning", 48, 84 },
            { "steel drum", "Steel Drum", "Struck", "Beaches", 52, 84 },
            { "lead", "Lead", "Electronic", "A tune that cuts through", 48, 96 },
            { "chip", "Chip", "Electronic", "An old game console", 40, 96 },
            { "soft chip", "Soft Chip", "Electronic", "The same, rounder, for a second voice or its bass", 28, 90 },
            { "pad", "Pad", "Electronic", "A wide cloud to lie under the rest", 36, 84 },
            { "stab", "Stab", "Electronic", "Short and wide, for dancing", 40, 88 },
            { "drums", "Drum Kit", "Drums", "Played by a drummer", 35, 81, true },
            { "drum machine", "Drum Machine", "Drums", "Deep kicks and claps, for dancing and lo-fi", 35, 81, true },
            { "big drums", "Big Drums", "Drums", "Huge, for battles and films", 35, 81, true },
        } };

        constexpr std::array<DrumKind, 16> DRUMS = { {
            { 36, "Kick", 'a' }, { 38, "Snare", 's' }, { 42, "Closed Hat", 'd' }, { 46, "Open Hat", 'f' }, { 39, "Clap", 'g' }, { 37, "Rim", 'h' },
            { 41, "Low Tom", 'j' }, { 45, "Tom", 'k' }, { 48, "High Tom", 'l' }, { 49, "Crash", 'q' }, { 51, "Ride", 'w' }, { 54, "Tambourine", 'e' },
            { 56, "Cowbell", 'r' }, { 70, "Shaker", 't' }, { 60, "High Hand Drum", 'y' }, { 61, "Low Hand Drum", 'u' },
        } };

        using Named = std::pair<const char*, Patch>;

        // Whole numbers of times the note itself, but for the bars, which is what makes them sound of wood or metal
        constexpr std::array<Named, 31> PATCHES = { {
            { "piano", { .kind = Kind::BARS, .gain = 0.62f, .release = 0.14f, .ring = 9.0f, .dull = 0.55f, .hammer = 0.35f, .partials = 16 } },
            { "electric piano", { .gain = 0.62f, .sine = 1.0f, .bend = 1.5f, .bendRatio = 1.0f, .bendFall = 0.5f, .decay = 2.4f, .sustain = 0.0f, .release = 0.18f, .trembling = 0.14f } },
            { "harpsichord", { .kind = Kind::STRING, .gain = 0.55f, .release = 0.06f, .ring = 2.6f, .dull = 0.06f, .hammer = 0.5f } },
            { "organ", { .kind = Kind::BARS, .gain = 0.34f, .attack = 0.02f, .release = 0.07f, .ring = 0.0f, .dull = 0.0f, .hammer = 0.05f, .partials = 7, .ratios = { 0.5f, 1.0f, 2.0f, 3.0f, 4.0f, 6.0f, 8.0f }, .levels = { 0.55f, 1.0f, 0.75f, 0.35f, 0.4f, 0.18f, 0.2f } } },
            { "music box", { .kind = Kind::BARS, .gain = 0.55f, .release = 1.2f, .ring = 1.8f, .dull = 0.5f, .hammer = 0.12f, .partials = 4, .ratios = { 1.0f, 2.0f, 6.27f, 9.1f }, .levels = { 1.0f, 0.25f, 0.18f, 0.06f } } },
            { "strings", { .gain = 0.24f, .saw = 1.0f, .players = 6, .detune = 13.0f, .cutoff = 2600.0f, .follow = 0.4f, .attack = 0.18f, .decay = 0.5f, .sustain = 0.9f, .release = 0.35f, .vibrato = 5.0f, .vibratoRate = 4.6f } },
            { "violin", { .gain = 0.36f, .saw = 0.9f, .breath = 0.012f, .players = 1, .cutoff = 3400.0f, .follow = 0.45f, .ringing = 0.12f, .attack = 0.07f, .sustain = 1.0f, .release = 0.12f, .vibrato = 22.0f, .vibratoRate = 5.8f, .vibratoAfter = 0.3f } },
            { "cello", { .gain = 0.46f, .saw = 0.9f, .breath = 0.01f, .players = 1, .cutoff = 1500.0f, .follow = 0.35f, .ringing = 0.12f, .attack = 0.09f, .sustain = 1.0f, .release = 0.16f, .vibrato = 16.0f, .vibratoRate = 5.0f, .vibratoAfter = 0.35f } },
            { "short strings", { .kind = Kind::STRING, .gain = 0.95f, .release = 0.2f, .ring = 0.55f, .dull = 0.62f, .hammer = 0.2f } },
            { "harp", { .kind = Kind::STRING, .gain = 0.95f, .release = 0.7f, .ring = 3.6f, .dull = 0.5f, .hammer = 0.1f } },
            { "guitar", { .kind = Kind::STRING, .gain = 0.9f, .release = 0.12f, .ring = 3.2f, .dull = 0.36f, .hammer = 0.25f } },
            { "electric guitar", { .gain = 0.2f, .saw = 0.6f, .square = 0.5f, .under = 0.15f, .duty = 0.42f, .players = 3, .detune = 7.0f, .cutoff = 2100.0f, .follow = 0.25f, .ringing = 0.25f, .open = 0.8f, .openFall = 0.12f, .attack = 0.003f, .decay = 1.6f, .sustain = 0.65f, .release = 0.08f, .vibrato = 9.0f, .vibratoAfter = 0.5f } },
            { "bass", { .kind = Kind::STRING, .gain = 1.15f, .release = 0.07f, .ring = 2.2f, .dull = 0.55f, .hammer = 0.3f } },
            { "deep bass", { .gain = 0.62f, .triangle = 0.25f, .sine = 1.0f, .cutoff = 700.0f, .follow = 0.3f, .attack = 0.006f, .decay = 0.8f, .sustain = 0.8f, .release = 0.09f } },
            { "synth bass", { .gain = 0.4f, .saw = 0.8f, .square = 0.4f, .under = 0.5f, .players = 2, .detune = 6.0f, .cutoff = 480.0f, .follow = 0.3f, .ringing = 0.42f, .open = 2.6f, .openFall = 0.14f, .attack = 0.003f, .decay = 0.35f, .sustain = 0.6f, .release = 0.06f } },
            { "flute", { .gain = 0.6f, .triangle = 0.35f, .sine = 0.8f, .breath = 0.05f, .cutoff = 4200.0f, .attack = 0.06f, .sustain = 1.0f, .release = 0.1f, .vibrato = 14.0f, .vibratoRate = 5.0f, .vibratoAfter = 0.35f, .trembling = 0.06f } },
            { "clarinet", { .gain = 0.36f, .square = 0.85f, .sine = 0.3f, .breath = 0.012f, .cutoff = 1900.0f, .follow = 0.4f, .attack = 0.045f, .sustain = 1.0f, .release = 0.08f, .vibrato = 5.0f, .vibratoAfter = 0.5f } },
            { "pan pipes", { .gain = 0.55f, .triangle = 0.3f, .sine = 0.8f, .breath = 0.22f, .cutoff = 3000.0f, .open = 1.2f, .openFall = 0.06f, .attack = 0.05f, .decay = 0.3f, .sustain = 0.85f, .release = 0.14f, .vibrato = 8.0f, .vibratoAfter = 0.4f } },
            { "brass", { .gain = 0.27f, .saw = 1.0f, .players = 3, .detune = 7.0f, .cutoff = 1500.0f, .follow = 0.4f, .ringing = 0.1f, .open = 1.3f, .openFall = 0.35f, .attack = 0.035f, .decay = 0.4f, .sustain = 0.85f, .release = 0.1f, .vibrato = 6.0f, .vibratoAfter = 0.5f } },
            { "horns", { .gain = 0.46f, .saw = 0.7f, .sine = 0.4f, .players = 3, .detune = 6.0f, .cutoff = 800.0f, .follow = 0.4f, .open = 0.7f, .openFall = 0.5f, .attack = 0.07f, .decay = 0.5f, .sustain = 0.9f, .release = 0.18f } },
            { "choir", { .gain = 0.3f, .saw = 0.55f, .triangle = 0.5f, .breath = 0.04f, .players = 6, .detune = 16.0f, .cutoff = 1250.0f, .follow = 0.2f, .ringing = 0.3f, .attack = 0.22f, .sustain = 1.0f, .release = 0.4f, .vibrato = 14.0f, .vibratoRate = 4.9f, .vibratoAfter = 0.3f } },
            { "marimba", { .kind = Kind::BARS, .gain = 0.85f, .release = 0.4f, .ring = 0.7f, .dull = 0.6f, .hammer = 0.3f, .partials = 3, .ratios = { 1.0f, 3.93f, 9.2f }, .levels = { 1.0f, 0.28f, 0.1f } } },
            { "vibraphone", { .kind = Kind::BARS, .gain = 0.62f, .release = 0.8f, .trembling = 0.3f, .ring = 4.0f, .dull = 0.45f, .hammer = 0.08f, .partials = 3, .ratios = { 1.0f, 4.0f, 10.0f }, .levels = { 1.0f, 0.2f, 0.05f } } },
            { "glockenspiel", { .kind = Kind::BARS, .gain = 0.5f, .release = 1.4f, .ring = 2.4f, .dull = 0.5f, .hammer = 0.15f, .partials = 4, .ratios = { 1.0f, 2.76f, 5.4f, 8.93f }, .levels = { 1.0f, 0.35f, 0.18f, 0.06f } } },
            { "bells", { .kind = Kind::BARS, .gain = 0.36f, .release = 2.5f, .ring = 6.0f, .dull = 0.4f, .hammer = 0.1f, .partials = 8, .ratios = { 0.5f, 1.0f, 1.2f, 1.5f, 2.0f, 2.52f, 3.0f, 4.2f }, .levels = { 0.6f, 0.8f, 0.6f, 0.4f, 0.9f, 0.3f, 0.25f, 0.2f } } },
            { "steel drum", { .kind = Kind::BARS, .gain = 0.55f, .release = 0.5f, .trembling = 0.1f, .ring = 1.1f, .dull = 0.35f, .hammer = 0.2f, .partials = 5, .ratios = { 1.0f, 2.0f, 2.98f, 4.05f, 5.2f }, .levels = { 1.0f, 0.65f, 0.3f, 0.25f, 0.1f } } },
            { "lead", { .gain = 0.24f, .saw = 0.8f, .square = 0.35f, .players = 3, .detune = 9.0f, .cutoff = 3800.0f, .follow = 0.4f, .ringing = 0.2f, .open = 0.8f, .openFall = 0.25f, .attack = 0.005f, .decay = 0.4f, .sustain = 0.8f, .release = 0.12f, .vibrato = 10.0f, .vibratoAfter = 0.3f } },
            { "chip", { .gain = 0.26f, .square = 1.0f, .duty = 0.25f, .attack = 0.002f, .decay = 0.14f, .sustain = 0.6f, .release = 0.03f, .vibrato = 9.0f, .vibratoRate = 6.0f, .vibratoAfter = 0.2f } },
            { "soft chip", { .gain = 0.5f, .triangle = 1.0f, .attack = 0.002f, .sustain = 1.0f, .release = 0.03f } },
            { "pad", { .gain = 0.22f, .saw = 0.6f, .square = 0.3f, .under = 0.25f, .players = 5, .detune = 18.0f, .cutoff = 1100.0f, .follow = 0.3f, .ringing = 0.15f, .attack = 0.5f, .decay = 1.0f, .sustain = 0.9f, .release = 0.9f, .vibrato = 4.0f, .vibratoRate = 3.0f } },
            { "stab", { .gain = 0.26f, .saw = 1.0f, .players = 5, .detune = 14.0f, .cutoff = 1300.0f, .follow = 0.4f, .ringing = 0.25f, .open = 2.0f, .openFall = 0.1f, .attack = 0.003f, .decay = 0.28f, .sustain = 0.12f, .release = 0.12f } },
        } };
    }

    std::span<const SoundKind> listSounds()
    {
        return SOUNDS;
    }

    const SoundKind* findSound(const std::string& name)
    {
        const auto it = std::find_if(SOUNDS.begin(), SOUNDS.end(), [&name](const SoundKind& each) { return each.pName == name || each.pLabel == name; });
        return it != SOUNDS.end() ? &*it : nullptr;
    }

    std::span<const DrumKind> listDrums()
    {
        return DRUMS;
    }

    const DrumKind* findDrum(int key)
    {
        const auto it = std::find_if(DRUMS.begin(), DRUMS.end(), [key](const DrumKind& each) { return each.key == key; });
        return it != DRUMS.end() ? &*it : nullptr;
    }

    const Patch* findPatch(const std::string& name)
    {
        const auto it = std::find_if(PATCHES.begin(), PATCHES.end(), [&name](const Named& each) { return each.first == name; });
        return it != PATCHES.end() ? &it->second : nullptr;
    }
}
