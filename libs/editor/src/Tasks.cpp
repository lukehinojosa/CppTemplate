#include "editor/Tasks.h"

#include <algorithm>
#include <cctype>
#include <vector>

#include <core/Assert.h>

namespace editor
{
    namespace
    {
        constexpr std::array ART = {
            Task{ .name = "bring-art",
                  .role = Role::ART,
                  .pTitle = "Bring in a drawing or a model",
                  .pWords = "import add asset sprite texture picture image sheet png jpg psd photoshop aseprite blender blend fbx obj glb mesh file",
                  .steps = { "Choose files, or drop them anywhere on the editor.", "Say what each one is and where it's seen from. That's guessed already, and is often right.", "Carry on in your own program. Each time you save, it changes here too." },
                  .button = { "Choose Files...", "asset browse" },
                  .pWindow = "Import" },
            Task{ .name = "draw",
                  .role = Role::ART,
                  .pTitle = "Draw a character or a thing",
                  .pWords = "pixel art sprite new create paint pencil aseprite photoshop canvas layer palette",
                  .steps = { "Give it a name, and say what it is and how many pixels it has.", "Draw with the left mouse button, and rub out with the right one.", "Press Ctrl+S to save it. It's in the game from then on.", "Press Try It to walk about with it." },
                  .button = { "New Drawing...", "drawing start" },
                  .pWindow = "Pixel Editor" },
            Task{ .name = "draw-move",
                  .role = Role::ART,
                  .pTitle = "Make a drawing walk",
                  .pWords = "animation animate frame timeline tag onion skin run cycle idle loop fps",
                  .steps = { "Press Copy below the drawing for another frame like this one, and change what moves. The one before shows faintly.", "Do that a few times, and drag over the numbers of those frames.", "Press Name a Move, and call it walk. The game plays it whenever it walks.", "Press Try It, and walk with W, A, S and D." },
                  .button = { "Show the Pixel Editor", "window open", "title", "Pixel Editor" },
                  .pWindow = "Pixel Editor" },
            Task{ .name = "draw-tiles",
                  .role = Role::ART,
                  .pTitle = "Draw the tiles of a level",
                  .pWords = "tileset tilemap tile sheet ground wall terrain autotile pixel art environment background",
                  .steps = { "Choose Simple Tiles in the Tile Painter, or a drawing of yours.", "Press Draw on It. Lines show where each tile is, and beside it is how they fit together.", "Press Ctrl+S, and the level looks like that." },
                  .button = { "Show the Tile Painter", "window open", "title", "Tile Painter" },
                  .pWindow = "Tile Painter" },
            Task{ .name = "try-art",
                  .role = Role::ART,
                  .pTitle = "See it move in the game",
                  .pWords = "preview test play try animation character stage walk run",
                  .steps = { "Click it in the Library.", "Press Try It on its card. Walk with W, A, S and D, and jump with Space.", "Change it here or in your own program and save, and it changes while you play.", "Press Back to Editing in the Stage window when you're done." },
                  .button = { "Show the Library", "window open", "title", "Library" },
                  .pWindow = "Library" },
            Task{ .name = "give-looks",
                  .role = Role::ART,
                  .pTitle = "Give something its art",
                  .pWords = "replace swap placeholder stand-in grey box sprite model skin reskin",
                  .steps = { "Whatever is made of plain grey shapes still waits for art.", "Click it in the Library, and drop your file on its card, or press Draw It there.", "Only its looks change. It still does all that it did." },
                  .button = { "Show What Needs Art", "library show", "needs", "art" },
                  .pWindow = "Library" },
            Task{ .name = "surfaces",
                  .role = Role::ART,
                  .pTitle = "Change what a surface is like",
                  .pWords = "material texture colour color paint shiny metal rough roughness glow emission shader normal map",
                  .steps = { "Click a model in the Library, and press Open under Looks on its card.", "Press the surface on the model, or find it under Surfaces.", "Change its colour, its picture, how rough it is or how much it glows. Your own file stays as it was." },
                  .button = { "Show the Library", "window open", "title", "Library" },
                  .pWindow = "Library" },
            Task{ .name = "name-moves",
                  .role = Role::ART,
                  .pTitle = "Name the moves of an animation",
                  .pWords = "animation clip rig skeleton bones armature action tag walk idle run loop mixamo",
                  .steps = { "Click it in the Library, and press Open under Moves on its card.", "Call them idle, walk, run, jump and fall, and they're used by themselves.", "A file called hero@walk.fbx gives hero.fbx a move called walk." },
                  .button = { "Show the Library", "window open", "title", "Library" },
                  .pWindow = "Library" },
            Task{ .name = "effects",
                  .role = Role::ART,
                  .pTitle = "Add dust, smoke or sparks",
                  .pWords = "particles particle system vfx fx effect fire explosion trail",
                  .steps = { "Click something in the Library.", "Press Add under Effects on its card, and choose one.", "Beside it, choose when it shows, such as at each footstep." },
                  .button = { "Show the Library", "window open", "title", "Library" },
                  .pWindow = "Library" },
        };

        constexpr std::array SOUND = {
            Task{ .name = "bring-sound",
                  .role = Role::SOUND,
                  .pTitle = "Bring in sounds",
                  .pWords = "import add asset wav ogg mp3 audio sfx sample clip recording file",
                  .steps = { "Choose files, or drop them anywhere on the editor.", "Listen to each, and set how loud it is.", "Carry on in your own program. Each time you save over the file, it changes here too." },
                  .button = { "Choose Files...", "asset browse" },
                  .pWindow = "Import" },
            Task{ .name = "give-sound",
                  .role = Role::SOUND,
                  .pTitle = "Give something a sound",
                  .pWords = "sfx audio source foley footstep jump attach assign",
                  .steps = { "Click it in the Library, and drop the sound on its card.", "It goes by the file's name: jump.wav is heard with the jump, and step.wav with each footstep." },
                  .button = { "Show What Needs Sound", "library show", "needs", "sound" },
                  .pWindow = "Library" },
            Task{ .name = "time-sound",
                  .role = Role::SOUND,
                  .pTitle = "Have it heard at the right moment",
                  .pWords = "trigger event cue sync timing frame when footstep animation marker",
                  .steps = { "Click what makes the sound in the Library.", "On its card, the list under the sound says when it's heard. Click it to choose another moment.", "That can be a move, each footstep, or something that happens, such as a door that opens." },
                  .button = { "Show the Library", "window open", "title", "Library" },
                  .pWindow = "Library" },
            Task{ .name = "loudness",
                  .role = Role::SOUND,
                  .pTitle = "Set how loud it is, and from how far off",
                  .pWords = "volume pitch gain level mix distance attenuation falloff rolloff spatial 3d loop looping",
                  .steps = { "Click what makes the sound in the Library.", "On its card, open Volume and Distance under the sound.", "Full within is how near it's at its loudest, and Silent past is where it can't be heard any more." },
                  .button = { "Show the Library", "window open", "title", "Library" },
                  .pWindow = "Library" },
            Task{ .name = "hear-sound",
                  .role = Role::SOUND,
                  .pTitle = "Hear it in the game",
                  .pWords = "preview listen test play try audition",
                  .steps = { "Click what makes the sound in the Library.", "Press Try It on its card, and walk with W, A, S and D.", "Save over the file in your own program, and the new one is heard from then on." },
                  .button = { "Show the Library", "window open", "title", "Library" },
                  .pWindow = "Library" },
            Task{ .name = "music",
                  .role = Role::SOUND,
                  .pTitle = "Put music or a hum in a level",
                  .pWords = "ambience ambient background song track loop score soundtrack bgm wind",
                  .steps = { "Drag the sound from the Project window into the Scene window.", "In the Inspector, turn on Loops. Raise Full within until it covers the level.", "Press Ctrl+S to save the level." },
                  .button = { "Show the Scene", "window open", "title", "Scene" },
                  .pWindow = "Scene" },
        };

        constexpr std::array DESIGN = {
            Task{ .name = "new-level",
                  .role = Role::DESIGN,
                  .pTitle = "Start a level",
                  .pWords = "scene map world room stage new create",
                  .steps = { "Give it a name, and tick For a 2D game if it's seen from the side.", "It has a floor and a camera already." },
                  .button = { "New Level...", "scene new", nullptr, nullptr, true },
                  .pWindow = "Scene" },
            Task{ .name = "paint-level",
                  .role = Role::DESIGN,
                  .pTitle = "Paint a 2D level",
                  .pWords = "tile tiles tilemap tileset map platformer ground wall terrain autotile brush draw layer",
                  .steps = { "Give it a name. It has some ground already, and simple tiles to paint more with.", "Choose something in the Tile Painter, and drag in the Scene window.", "The right mouse button takes what's there. E rubs out, and Ctrl+Z goes back.", "Press Play to walk in it, once there's a player from the Library." },
                  .button = { "New Level...", "scene new", "tiles", "yes", true },
                  .pWindow = "Tile Painter" },
            Task{ .name = "fill-level",
                  .role = Role::DESIGN,
                  .pTitle = "Put things in it",
                  .pWords = "place drag drop object prefab spawn move position build block out",
                  .steps = { "Drag something from the Library into the Scene window.", "Drag its arrows to move it. Hold Ctrl to go in steps.", "Hold the right mouse button to look around, with W, A, S and D to fly.", "Press Ctrl+S to save the level." },
                  .button = { "Show the Scene", "window open", "title", "Scene" },
                  .pWindow = "Scene" },
            Task{ .name = "make-thing",
                  .role = Role::DESIGN,
                  .pTitle = "Make a hero, a coin or an enemy",
                  .pWords = "player character item pickup collectible npc spikes trap checkpoint goal door new create entity actor",
                  .steps = { "Choose something that works already, and where it's seen from.", "It's made of plain shapes until somebody gives it art, which changes nothing that it does." },
                  .button = { "New...", "library new", "from", "coin" },
                  .pWindow = "Library" },
            Task{ .name = "lock-door",
                  .role = Role::DESIGN,
                  .pTitle = "Lock a door with a key",
                  .pWords = "unlock gate need inventory quest condition",
                  .steps = { "Make a Key in the Library, and then a Door.", "On the door's card, type key at Needs.", "Put both in the level. Whoever has touched the key can open the door." },
                  .button = { "New Door...", "library new", "from", "door" },
                  .pWindow = "Library" },
            Task{ .name = "change-behaviour",
                  .role = Role::DESIGN,
                  .pTitle = "Change what something does",
                  .pWords = "behaviour behavior script logic component health damage speed settings ai patrol talk dialogue",
                  .steps = { "Click it in the Library.", "What it does is on its card, under Behaviours, to change right there.", "Add has more, such as talking, patrolling or having health." },
                  .button = { "Show the Library", "window open", "title", "Library" },
                  .pWindow = "Library" },
            Task{ .name = "feel",
                  .role = Role::DESIGN,
                  .pTitle = "Change how walking and jumping feel",
                  .pWords = "speed gravity jump height movement controller controls platformer tune",
                  .steps = { "Click the player in the Library, and press Try It on its card.", "In the Stage window, drag Walks, Jumps and Falls while you play.", "It's kept with the player, in every level." },
                  .button = { "Show the Library", "window open", "title", "Library" },
                  .pWindow = "Library" },
            Task{ .name = "link-events",
                  .role = Role::DESIGN,
                  .pTitle = "Have one thing make another happen",
                  .pWords = "event trigger switch button lever link cause logic flow chart graph blueprint visual scripting",
                  .steps = { "The Event System window shows what happens on the one side, and what can be done about it on the other.", "Drag a line from the one to the other, such as from a lever to a gate.", "It lights up there while you play." },
                  .button = { "Show the Event System", "window open", "title", "Event System" },
                  .pWindow = "Event System" },
            Task{ .name = "play-level",
                  .role = Role::DESIGN,
                  .pTitle = "Play it",
                  .pWords = "run start test playtest try game",
                  .steps = { "Press Play at the top, or Ctrl+P. The same stops it again.", "Things can be moved while it plays. Afterwards the button beside Play lists that, to keep what was better." },
                  .button = { "Play", "play start" },
                  .pWindow = "Game" },
        };

        constexpr std::array CODE = {
            Task{ .name = "new-component",
                  .role = Role::CODE,
                  .pTitle = "Write a behaviour of your own",
                  .pWords = "component script class c++ cpp code new create programming",
                  .steps = { "Choose an object first if it should have it at once.", "Give it a name such as DoorBell. Its code is written, built and opened in the Inspector.", "HELP, in its header, is what the others read about it in the Library.", "Save the code, and it's built and swapped in by itself." },
                  .button = { "New Component...", "component new", nullptr, nullptr, true },
                  .pWindow = "Inspector" },
            Task{ .name = "watch-events",
                  .role = Role::CODE,
                  .pTitle = "See who tells whom, and what happened",
                  .pWords = "event message signal delegate subscribe listener observer history log graph",
                  .steps = { "The Event System window has every event, with who tells of it and who hears it.", "While the game plays, its history says what happened, and why something didn't.", "The pause beside an event stops the game when it happens." },
                  .button = { "Show the Event System", "window open", "title", "Event System" },
                  .pWindow = "Event System" },
            Task{ .name = "stop-time",
                  .role = Role::CODE,
                  .pTitle = "Stop time and look closer",
                  .pWords = "debug debugger pause step frame rewind breakpoint inspect watch",
                  .steps = { "Ctrl+Shift+P pauses the game, Ctrl+Alt+P moves it on by one step, and Ctrl+Alt+O goes one back.", "The Hierarchy and the Inspector show its objects as they are then, and can change them." },
                  .button = { "Show the Inspector (Debug)", "window open", "title", "Inspector (Debug)" },
                  .pWindow = "Inspector (Debug)" },
            Task{ .name = "costs",
                  .role = Role::CODE,
                  .pTitle = "Find out what makes a frame slow",
                  .pWords = "profile profiler performance fps frame rate lag optimise optimize gpu cpu milliseconds",
                  .steps = { "Open the Costs window and play.", "It has each part of a frame, with its time on the processor and on the graphics card." },
                  .button = { "Show the Costs", "window open", "title", "Costs" },
                  .pWindow = "Costs" },
            Task{ .name = "package",
                  .role = Role::CODE,
                  .pTitle = "Make a copy to give to players",
                  .pWords = "build export release ship zip publish distribute installer apk",
                  .steps = { "Choose what it's for, such as Windows.", "It says where the finished file is." },
                  .button = { "Make a Package...", "package open" },
                  .pWindow = "Package" },
            Task{ .name = "terminal",
                  .role = Role::CODE,
                  .pTitle = "Do any of it from a terminal",
                  .pWords = "cli command line shell script automate automation agent ci",
                  .steps = { "Everything in the menus is a command too, and so is most of the rest. \"engine help\" lists them.", "They work on the editor that's open. \"engine workspace tasks code\" says what this window says." },
                  .button = { "Find a Command", "search open" } },
        };

        constexpr std::array ANYONE = {
            Task{ .name = "ask",
                  .role = std::nullopt,
                  .pTitle = "Ask someone for what you need",
                  .pWords = "request todo ticket note message need wish comment",
                  .steps = { "Say what it is in your own words, such as footsteps on two frames of the walk.", "It waits in the Start window of whoever makes such things, once they have your files." },
                  .button = { "Ask...", "request write" } },
        };

        std::vector<Task> gatherTasks()
        {
            std::vector<Task> all(ART.begin(), ART.end());
            all.insert(all.end(), SOUND.begin(), SOUND.end());
            all.insert(all.end(), DESIGN.begin(), DESIGN.end());
            all.insert(all.end(), CODE.begin(), CODE.end());
            all.insert(all.end(), ANYONE.begin(), ANYONE.end());
            CORE_ASSERT(all.size() > getRoles().size());
            return all;
        }
    }

    std::span<const Task> getTasks()
    {
        static const std::vector<Task> all = gatherTasks();
        CORE_ASSERT(!all.empty());
        return all;
    }

    const Task* findTask(std::string_view name)
    {
        const std::span<const Task> all = getTasks();
        const auto it = std::find_if(all.begin(), all.end(), [name](const Task& task) { return task.name == name; });
        CORE_ASSERT(it == all.end() || it->pTitle != nullptr);
        return it != all.end() ? &*it : nullptr;
    }
}
