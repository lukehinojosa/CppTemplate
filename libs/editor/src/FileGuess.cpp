#include "editor/FileGuess.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <map>

#include <core/Assert.h>
#include <objects/MoveNames.h>

#include "editor/Things.h"

namespace editor
{
    using engine::FileChoices;
    using objects::splitName;

    namespace
    {
        constexpr std::array<FileLabel, 7> KINDS = { {
            { "character", "Character", "Someone or something that lives in the game, such as a villager or an enemy" },
            { "player", "Player", "Who the player plays as" },
            { "interactable", "Interactable", "Something to use, open, push or pick up, such as a chest or a coin" },
            { "environment", "Environment", "What the place is made of, such as a tree, a wall or a tile" },
            { "ui", "UI", "Part of a menu or of what's over the game, such as a button or a health bar" },
            { "effect", "Effect", "Something that comes and goes, such as smoke or a flash" },
            { "other", "Something else", "None of these, which is fine" },
        } };
        constexpr std::array<FileLabel, 7> VIEWS = { {
            { "side", "Side", "From the side, as in a platformer" },
            { "top-down", "Top-down", "From above, as in many adventures" },
            { "2.5d", "2.5D", "Flat, but in a place with depth" },
            { "3d", "3D", "From anywhere" },
            { "first-person", "First person", "Through someone's eyes, often in their hands" },
            { "menu", "Menu", "On the screen itself" },
            { "unsure", "Not sure yet", "It can be chosen at any time" },
        } };
        constexpr std::array<FileLabel, 4> BODIES = { {
            { "none", "Nothing to bump into", "Others go right through it" },
            { "still", "Solid, and stays put", "As a wall or a tree is" },
            { "moves", "Solid, and can be knocked about", "As a crate is" },
            { "walks", "Walks about on its feet", "Up steps and slopes and along walls, as people do" },
        } };

        struct Hint
        {
            std::string_view kind;
            std::string_view words; // With a space around each
        };
        // The first that has a word in the file's name wins, and after that in the names of its folders
        constexpr std::array<Hint, 6> HINTS = { {
            { "ui", " ui hud gui menu button icon icons cursor panel logo font slider checkbox healthbar crosshair " },
            { "effect", " effect effects fx vfx explosion smoke spark sparks fire flame flash dust splash muzzle beam magic slash " },
            { "player", " player hero protagonist mc avatar " },
            { "character", " character characters npc npcs enemy enemies monster monsters villager boss guard knight wizard person people man woman animal cat dog bird slime skeleton zombie robot footstep footsteps voice " },
            { "interactable", " interactable interactables item items pickup pickups chest door coin gem key lever switch potion crate barrel weapon sword gun shield loot collectible " },
            { "environment", " environment environments prop props tile tiles tileset tree trees rock rocks wall walls floor ground grass bush flower house building roof fence bridge terrain background bg sky cloud lamp table chair stairs ambience wind rain level map world " },
        } };
        constexpr std::string_view MOVING = " walk run idle jump attack fall climb crouch wave talk sleep swim roll dash hurt die death ";
        constexpr std::string_view SIDEWAYS = " side jump fall climb ladder platformer ";
        constexpr std::string_view STANDING = " idle stand standing breathe breathing rest ";
        constexpr std::string_view PASSED_THROUGH = " background bg backdrop parallax sky cloud clouds flower flowers grass bush sun moon star stars "; // When it's drawn
        constexpr std::string_view FROM_ABOVE = " top topdown down up north south above ";

        constexpr std::string_view TILED = " tile tiles tileset tilesets tilemap tilesheet ";

        [[nodiscard]] bool hasAny(std::span<const std::string> words, std::string_view wanted)
        {
            const auto isIn = [wanted](const std::string& word)
            {
                std::string spaced = " ";
                spaced.append(word).append(" ");
                return !word.empty() && wanted.find(spaced) != std::string_view::npos;
            };
            CORE_ASSERT(wanted.starts_with(' ') && wanted.ends_with(' '));
            return std::any_of(words.begin(), words.end(), isIn);
        }

        std::string findHinted(std::span<const std::string> words)
        {
            const auto it = std::find_if(HINTS.begin(), HINTS.end(), [words](const Hint& hint) { return hasAny(words, hint.words); });
            CORE_ASSERT(it == HINTS.end() || !it->kind.empty());
            return it != HINTS.end() ? std::string(it->kind) : std::string();
        }

        std::vector<std::string> listMoves(const FileFacts& facts)
        {
            std::vector<std::string> words;
            for (const FileFacts::Move& move : facts.moves)
            {
                const std::vector<std::string> own = splitName(move.name);
                words.insert(words.end(), own.begin(), own.end());
            }
            CORE_ASSERT(words.size() >= facts.moves.size());
            return words;
        }

        std::string guessKind(const FileFacts& facts, const std::string& path)
        {
            const std::size_t slash = path.rfind('/');
            const std::string name = path.substr(slash == std::string::npos ? 0 : slash + 1);
            const std::string folders = slash == std::string::npos ? std::string() : path.substr(0, slash);
            std::string byName = findHinted(splitName(name.substr(0, name.rfind('.'))));
            CORE_ASSERT(!name.empty());
            if (!byName.empty())
            {
                return byName;
            }
            if (hasAny(listMoves(facts), MOVING) || (facts.sort == FileFacts::Sort::MODEL && facts.hasBones))
            {
                return "character";
            }
            const std::string byFolder = findHinted(splitName(folders));
            const bool isPlace = facts.sort == FileFacts::Sort::MODEL || facts.sort == FileFacts::Sort::PICTURE;
            return !byFolder.empty() ? byFolder : isPlace ? "environment" : "other";
        }

        // What most of the others of the same sort are seen from
        std::string findUsualView(std::span<const FileChoices> others)
        {
            std::map<std::string, int> counts;
            for (const FileChoices& other : others)
            {
                const bool isOwnKind = other.view.empty() || other.view == "menu" || other.view == "unsure" || other.view == "3d";
                counts[isOwnKind ? std::string() : other.view]++;
            }
            counts.erase(std::string());
            const auto it = std::max_element(counts.begin(), counts.end(), [](const std::pair<const std::string, int>& one, const std::pair<const std::string, int>& other) { return one.second < other.second; });
            CORE_ASSERT(it == counts.end() || it->second > 0);
            return it != counts.end() ? it->first : std::string();
        }

        std::string guessView(const FileFacts& facts, const std::string& path, const std::string& kind, std::span<const FileChoices> others)
        {
            if (facts.sort == FileFacts::Sort::SOUND || facts.sort == FileFacts::Sort::OTHER)
            {
                return {}; // Those aren't seen
            }
            if (kind == "ui" || facts.sort == FileFacts::Sort::MODEL)
            {
                return kind == "ui" ? "menu" : "3d";
            }
            const std::vector<std::string> moves = listMoves(facts);
            const std::vector<std::string> names = splitName(path);
            const std::string usual = findUsualView(others);
            CORE_ASSERT(usual != "menu");
            const bool isAbove = hasAny(moves, FROM_ABOVE) || hasAny(names, FROM_ABOVE);
            const bool isSide = hasAny(moves, SIDEWAYS) || hasAny(names, SIDEWAYS);
            return isAbove ? "top-down" : isSide ? "side" : !usual.empty() ? usual : hasAny(moves, MOVING) ? "side" : "unsure";
        }

        // How large the tiles in it are, in pixels, or 0 when it doesn't seem to have any
        int guessTile(const FileFacts& facts, const std::string& path)
        {
            constexpr std::array<int, 5> SIDES = { 16, 32, 8, 24, 64 }; // The most usual first
            const std::string name = path.substr(path.rfind('/') + 1);
            CORE_ASSERT(!name.empty());
            if (!hasAny(splitName(name.substr(0, name.rfind('.'))), TILED))
            {
                return 0;
            }
            const auto isNamed = [&name](int side) { return name.find(std::to_string(side) + "x" + std::to_string(side)) != std::string::npos; };
            const auto isFitting = [&facts](int side) { return facts.width % side == 0 && facts.height % side == 0 && facts.width + facts.height > side * 2; };
            const auto named = std::find_if(SIDES.begin(), SIDES.end(), isNamed);
            const auto fitting = std::find_if(SIDES.begin(), SIDES.end(), isFitting);
            CORE_ASSERT(facts.width >= 0 && facts.height >= 0);
            return named != SIDES.end() ? *named : fitting != SIDES.end() ? *fitting : 0;
        }

        // Many are made in centimetres, or in no size at all
        float guessScale(const FileFacts& facts)
        {
            constexpr float TALLEST = 50.0f; // Nothing but a place is taller
            constexpr float SHORTEST = 0.02f;
            const float longest = std::max({ facts.size.x, facts.size.y, facts.size.z });
            const bool isPerson = facts.hasBones;
            CORE_ASSERT(longest >= 0.0f);
            if (longest > TALLEST && (isPerson || longest > TALLEST * 4.0f))
            {
                return 0.01f;
            }
            return longest > 0.0f && longest < SHORTEST ? 100.0f : 1.0f;
        }
    }

    std::span<const FileLabel> getFileKinds()
    {
        return KINDS;
    }

    std::span<const FileLabel> getFileViews()
    {
        return VIEWS;
    }

    std::span<const FileLabel> getFileBodies()
    {
        return BODIES;
    }

    const FileLabel* findLabel(std::span<const FileLabel> labels, std::string_view name)
    {
        const auto isSame = [name](const FileLabel& label)
        {
            const std::string_view shown = label.pLabel;
            const auto isLetter = [](char one, char other) { return std::tolower((unsigned char)one) == std::tolower((unsigned char)other); };
            return label.name == name || std::equal(shown.begin(), shown.end(), name.begin(), name.end(), isLetter) || (name.ends_with('s') && std::equal(shown.begin(), shown.end(), name.begin(), name.end() - 1, isLetter));
        };
        const auto it = std::find_if(labels.begin(), labels.end(), isSame);
        CORE_ASSERT(it == labels.end() || it->pHelp != nullptr);
        return it != labels.end() ? &*it : nullptr;
    }

    std::string guessBody(const FileFacts& facts, std::span<const std::string> kinds, const std::string& path)
    {
        const auto isOne = [kinds](std::string_view kind) { return std::find(kinds.begin(), kinds.end(), kind) != kinds.end(); };
        CORE_ASSERT(findLabel(BODIES, "walks") != nullptr);
        const bool isPicture = facts.sort == FileFacts::Sort::PICTURE;
        if (facts.sort != FileFacts::Sort::MODEL && !isPicture)
        {
            return {};
        }
        if (facts.isOnlyMoves || (isPicture && (isOne("ui") || hasAny(splitName(path.substr(path.rfind('/') + 1)), PASSED_THROUGH))))
        {
            return "none";
        }
        return isOne("character") || isOne("player") ? "walks" : isOne("interactable") || isOne("environment") ? "still" : "none";
    }

    FileChoices guessChoices(const FileFacts& facts, const std::string& path, std::span<const FileChoices> others)
    {
        constexpr float QUIET = 0.35f; // Louder than this is left alone
        constexpr float WANTED = 0.7f;
        FileChoices choices;
        CORE_ASSERT(!path.empty());
        choices.kinds = { guessKind(facts, path) };
        choices.view = guessView(facts, path, choices.kinds.front(), others);
        choices.body = guessBody(facts, choices.kinds, path);
        if (facts.sort == FileFacts::Sort::PICTURE)
        {
            choices.isSmooth = !facts.isPixelArt;
            choices.frameWidth = facts.frameWidth;
            choices.frameHeight = facts.frameHeight;
            const auto isAlike = [&choices](const FileChoices& other) { return other.pixelsPerMetre > 0.0f && other.isSmooth == choices.isSmooth; };
            const auto it = std::find_if(others.begin(), others.end(), isAlike);
            choices.pixelsPerMetre = it != others.end() ? it->pixelsPerMetre : 0.0f; // So that they go together
            const int tile = choices.kinds.front() == "environment" ? guessTile(facts, path) : 0;
            if (tile > 0)
            {
                choices.tiles.width = tile;
                choices.tiles.height = tile;
                choices.frameWidth = 0;
                choices.frameHeight = 0;
                choices.pixelsPerMetre = choices.pixelsPerMetre > 0.0f ? choices.pixelsPerMetre : (float)tile;
            }
        }
        if (facts.sort == FileFacts::Sort::MODEL)
        {
            choices.scale = guessScale(facts);
        }
        if (facts.sort == FileFacts::Sort::SOUND && facts.loudest > 0.01f && facts.loudest < QUIET)
        {
            choices.loudness = std::round(WANTED / facts.loudest * 10.0f) / 10.0f;
        }
        CORE_ASSERT(findLabel(KINDS, choices.kinds.front()) != nullptr);
        return choices;
    }

    std::string guessMove(const engine::Skeleton& skeleton)
    {
        std::string only;
        for (int i = 0; i < skeleton.getAnimationCount(); i++)
        {
            const std::string& name = skeleton.getAnimationName(i);
            if (hasAny(splitName(name), STANDING))
            {
                return name;
            }
            only = i == 0 && skeleton.goesRound(i) ? name : std::string();
        }
        CORE_ASSERT(only.empty() || skeleton.getAnimationCount() == 1);
        return only;
    }

    std::string guessMove(const engine::SpriteSheet& sheet)
    {
        for (int i = 0; i < sheet.getMotionCount(); i++)
        {
            if (hasAny(splitName(sheet.getMotion(i).name), STANDING))
            {
                return sheet.getMotion(i).name;
            }
        }
        const bool isOnly = sheet.getMotionCount() == 1 && sheet.getMotion(0).goesRound && sheet.getMotion(0).frames.size() > 1;
        CORE_ASSERT(!isOnly || !sheet.getMotion(0).name.empty());
        return isOnly ? sheet.getMotion(0).name : std::string();
    }

    std::string describeChoices(const FileChoices& choices)
    {
        std::string text;
        for (const std::string& kind : choices.kinds)
        {
            const FileLabel* pLabel = findLabel(KINDS, kind);
            text += (text.empty() ? "" : " and ") + (pLabel != nullptr ? std::string(pLabel->pLabel) : startLarge(kind)); // One of the project's own
        }
        const FileLabel* pView = findLabel(VIEWS, choices.view);
        if (pView == nullptr || pView->name == "unsure" || pView->name == "menu")
        {
            return text;
        }
        const std::string view = pView->pLabel;
        const std::string shown = view.front() >= '0' && view.front() <= '9' ? view : (char)std::tolower((unsigned char)view.front()) + view.substr(1);
        CORE_ASSERT(!shown.empty());
        return text + (text.empty() ? "" : ", ") + shown + (pView->name == "side" || pView->name == "top-down" ? " view" : "");
    }
}
