#pragma once

#include <cstdint>
#include <limits>
#include <memory>
#include <optional>
#include <string>
#include <vector>

#include <engine/HostWindow.h>
#include <engine/Lighting.h>
#include <engine/Loader.h>
#include <engine/SavedValues.h>
#include <engine/Texture.h>
#include <objects/Link.h>

#include "Builder.h"
#include "CodePlace.h"
#include "Commands.h"
#include "GameCode.h"
#include "Layouts.h"
#include "Drawings.h"
#include "EffectFiles.h"
#include "Edits.h"
#include "EventChart.h"
#include "GameLink.h"
#include "HandedInput.h"
#include "Importer.h"
#include "Listener.h"
#include "LogKeeper.h"
#include "OpenScene.h"
#include "PackageFetcher.h"
#include "Packages.h"
#include "ReleaseMaker.h"
#include "FileGuess.h"
#include "Library.h"
#include "Player.h"
#include "ProjectFiles.h"
#include "ProjectSettings.h"
#include "Projects.h"
#include "SearchBox.h"
#include "SongFiles.h"
#include "SoundFiles.h"
#include "Stage.h"
#include "TilePainter.h"
#include "WorldPainter.h"
#include "Window.h"

namespace objects
{
}

namespace editor
{
    class SceneRenderer;
    class SoundWindow;
    struct AroundCapture;

    // The editor itself: one window with everything docked in it, and the game of the project that's open running inside.
    // See "The editor" in the README.
    class Editor
    {
    public:
        explicit Editor(Workplace workplace);
        ~Editor();
        Editor(const Editor&) = delete;
        Editor& operator=(const Editor&) = delete;

        // Until it's closed. Opens a project by its name, or the last one when there's no name. False if there's no window.
        [[nodiscard]] bool run(const std::string& project);
        void close() { mIsClosing = true; }

        Commands& getCommands() { return mCommands; }
        Player& getPlayer() { return mPlayer; }
        LogKeeper& getLog() { return mLog; }

        const std::vector<Project>& getProjects() const { return mProjects; }
        // Null when none is open
        const Project* getProject() const { return mpProject; }
        // From the next frame, unless it's open already. False when there's no project by that name.
        [[nodiscard]] bool openProject(const std::string& name);
        // Builds the open project beside everything else, and then swaps its code for the new one. A game that's being played
        // starts again with that when it was asked for, and otherwise it's kept until the game stops.
        [[nodiscard]] bool buildProject(bool isAskedFor);
        // Of a file, counted from the folder with every project in it. Nought is for anywhere.
        void openCode(const std::string& path, int line);
        // Of a file counted from the project's folder instead
        void openText(const std::string& path);
        // Writes one, builds it, and then adds it to what's chosen now
        [[nodiscard]] core::Result<std::string> addNewComponent(const std::string& name);
        const Builder& getBuilder() const { return mBuilder; }
        const ReleaseMaker& getReleaseMaker() const { return mReleaseMaker; }
        const Packages& getPackages() const { return mPackages; }
        // The package that's being made, or was the last time
        struct MadePackage
        {
            PackageFetcher packer; // For a .zip
            std::string place; // Of the .zip or the folder, once it's there
            std::string problem;
        };
        const MadePackage& getMadePackage() const { return mMadePackage; }
        // Files that use something from a package in the project, going by the scenes as they are now
        std::vector<std::string> findPackageUsers(const AddedPackage& added);
        const Workplace& getWorkplace() const { return mWorkplace; }

        // The scene file that's being worked on, if one is
        OpenScene& getScene() { return mScene; }
        // Changes what the Hierarchy and the Scene view show: that scene, or the objects of the game while it plays, whose
        // changes are gone once it stops
        Edits& getEdits();

        // In GlobalCommands.cpp. What's there in every scene is a file of its own, beside whichever scene is open.
        OpenScene& getGlobal() { return mGlobal; }
        // The same as getEdits() for that. Null when there's none, and while a prefab is open, as that's for any scene.
        Edits* findGlobalEdits();
        // Both, without those that have nothing open
        std::vector<Edits*> listEdits();
        // Those with something chosen, or else the scene's
        Edits& getChosenEdits();
        // Menus of ready-made shaders, which go into that folder
        void drawNewShaders(const std::string& folder);
        // The same for one of what's chosen that has no file yet, by its component's name
        void drawShaderStart(bool isForCamera, const std::string& component);
        // Those with that object, or else the scene's
        Edits& getEditsWith(objects::Id id);
        // Chooses them in whichever has the last one, or nothing in either
        void choose(const Edits::Ids& ids);
        // Makes the file and has the project's settings name it, unless there's one already
        [[nodiscard]] core::Result<bool> makeGlobal();
        // Inside another in either, or outside all others there. Moving between the two keeps what points at them.
        [[nodiscard]] Edits::Outcome moveObjects(const Edits::Ids& ids, bool isToGlobal, objects::Id parent, std::size_t place = objects::World::AT_END);
        // Those to add something to, making the Global scene if there's none yet
        core::Result<Edits*> openEdits(bool isGlobal);
        // With "Global:" in front for those that are
        std::string namePath(const objects::GameObject& object);
        // In ValueCommands.cpp. One that components publish by name, or that was saved by one that isn't here. Use it at once.
        struct ShownValue
        {
            std::string name;
            std::optional<objects::NamedValue> published{};
            core::Data saved{};
        };
        // Those of the game while it plays, and otherwise of what's open
        std::vector<ShownValue> listNamedValues();
        // In EventCommands.cpp. An event, with every component that tells of it or hears it. Use it at once.
        struct ShownEvent
        {
            struct End
            {
                objects::Id object;
                objects::Id component;
                std::string type; // Of that component
                objects::Connection connection;
            };

            std::string name;
            std::vector<End> ends{};
            // Whoever tells of it
            std::vector<objects::Property> listCarried() const;
        };
        // By name. Those of the game while it plays, and otherwise of what's open.
        std::vector<ShownEvent> listEvents();
        // In LinkCommands.cpp. Those that have an object do something, from any other. Use them at once.
        std::vector<objects::Link*> listLinksTo(const objects::GameObject& object);
        // Links to make at once: from each that tells of the event to each that does something about it
        struct LinkWish
        {
            Edits::Ids senders{}; // None for an event from anyone
            std::string event;
            Edits::Ids targets{}; // None for each sender itself
            std::string does;
            core::Data steps = core::Data::makeGroup(); // With "with", as Link lists them
            std::vector<EventChart::Part> replaced{}; // Those they're instead of
        };
        // As one change, on the senders or else on the targets. Those that were made or changed.
        [[nodiscard]] core::Result<std::vector<EventChart::Part>> makeLinks(const LinkWish& wanted);
        // What one is given, and what it has on the way there, or empty when it's gone
        core::Data describeSteps(const EventChart::Part& link);
        // Both worlds, for an EventChart
        std::vector<EventChart::Source> listSources();
        // Those of the scenes that are open, whatever plays
        std::vector<EventChart::Source> listEdited();
        // An event is chosen instead of any object, for the Inspector to say all about it
        void chooseEvent(const std::string& event);
        // Empty when there's none, or once an object is chosen
        std::string getChosenEvent();
        // In HistoryCommands.cpp. What pauses the game when it happens, which is remembered between runs.
        [[nodiscard]] bool hasStop(const objects::EventHistory::Stop& stop) const;
        void setStop(const objects::EventHistory::Stop& stop, bool isOn);
        // Has something done in the game that plays, for a menu or a button, saying why in the log if it fails
        void act(const objects::HandAct& act);
        // Or empty when it isn't there
        std::string nameId(objects::Id id);
        // Has the Inspector go to a component of what's chosen
        void showComponent(objects::Id component) { mShownComponent = component; }
        // Whether that's the one, which is only said once
        [[nodiscard]] bool takeShownComponent(objects::Id component);
        // The code where a kind of component tells of an event or hears it
        [[nodiscard]] core::Result<CodePlace> findConnection(const std::string& component, const std::string& event) const;
        // What the game remembers: its own while it plays, or as the file had it when it was last read
        engine::SavedValues& getSaved();
        void readSaved();

        // In PlayChangeCommands.cpp. Something that was changed by hand while the game played, and how it stands in the scene.
        struct ShownChange
        {
            PlayChange change;
            std::string path; // Of its object
            std::string what; // Such as "Light.intensity", or what was done to it
            std::string from{}; // What a value is in the scene, unless it's kept
            std::string to{};
            bool isKept = false;
            std::string problem{}; // Why it can't be kept as things are, or empty
            std::size_t place = 0; // Among all of them as they were made, as here each object's are together
        };
        // Those of the game that plays, or else of the one that did last
        const std::vector<ShownChange>& listPlayChanges();
        // Puts them in the scene and the Global one, as one change to undo. How many that was.
        std::size_t keepPlayChanges(const std::vector<std::size_t>& which);

        // In SearchCommands.cpp. What there is to use, choose or open whose name or the like has all of those words, or only of
        // one kind. With no words it's what was found and used last, or all of that kind.
        std::vector<Found> search(const std::string& text, std::optional<Found::Kind> kind = {});
        // Something else each time there's something else to find
        std::string describeSearched();
        [[nodiscard]] bool canUse(const Found& found) const;
        // Runs it, chooses it and goes to it, or opens it. Or only shows where it is. What a command that was typed answers.
        core::Result<std::string> useFound(const Found& found, bool isOnlyShown);
        // One of the project's: a scene or a prefab here, and anything else in the computer's own program for it
        void openFile(const std::string& path);

        // Whichever still has something to settle, the scene first
        OpenScene& getUnsettled();
        // Without the Global one
        std::vector<std::string> listScenes() const;
        // Those of the project that's open
        ProjectFiles& getFiles() { return mFiles; }
        Importer& getImporter() { return mImporter; }
        // In LibraryCommands.cpp. What the game is made of, by category, and what's still needed.
        Library& getLibrary() { return mLibrary; }
        // In DrawingCommands.cpp. Those that are open in the Pixel Editor.
        Drawings& getDrawings() { return mDrawings; }
        // In EffectCommands.cpp. Those that are open in the Effect Editor.
        EffectFiles& getEffects() { return mEffects; }
        // Shows what a new one can begin with, for something in the Library if that's given
        void startEffect(const std::string& name = {}, const std::string& thing = {});
        // In SoundCommands.cpp. Those that are open in the Sound Editor.
        SoundFiles& getSounds() { return mSounds; }
        // Those that are open in the Music Maker, whose commands are in MusicCommands.cpp
        SongFiles& getSongs() { return mSongs; }
        // Shows what a new one can begin with, for something in the Library if that's given
        void startSound(const std::string& name = {}, const std::string& thing = {});
        // A new one in the project, which is opened then
        core::Result<core::Data> addSound(const std::string& name, const SoundMix& mix, const std::string& thing = {});
        // Lets someone say what a new one is to be, and what in the Library it's for
        void startDrawing(const std::string& name = {}, const std::string& thing = {});
        // In TileCommands.cpp. What levels are painted with in the Scene window.
        TilePainter& getPainter() { return mPainter; }
        // In WorldCommands.cpp. What shapes the ground, plants it and paints the sky there.
        WorldPainter& getWorldPainter() { return mWorldPainter; }
        // Those with one of these endings, such as ".prefab": what the project has itself, and what's beside the built games
        std::vector<std::string> findFilesFor(std::string_view endings) const;
        // Shows one of those as a card with all its parts
        void showCard(const std::string& path);
        // Lets someone write what they need, for that part of it, or for anything when there's no path
        void startAsking(const std::string& path, std::optional<Part> part, const std::string& at = {});
        void startAnswering(const Request& request);
        // In ImportCommands.cpp. What a file can be, with the project's own categories. Use them at once.
        std::vector<FileLabel> listKinds() const;
        // Shows those, and what's inside those that are folders, in the Import window.
        void reviewImports(const std::vector<std::string>& paths);
        // Something being tried out in place of the game
        Stage& getStage() { return mStage; }
        // For what's played with elsewhere, such as a phone
        HandedInput& getHandedInput() { return mHandedInput; }
        const ProjectSettings& getSettings() const { return mSettings; }
        // The one a command names, or what's chosen when it doesn't
        core::Result<Edits::Ids> findNamed(const std::string& name);
        engine::HostWindow& getHost() { return mHost; }
        // Where it keeps layouts, pictures and what was open
        const std::string& getFolder() const { return mFolder; }
        // Whether the game's own components are there to be used
        [[nodiscard]] bool hasCode() const { return mCode.isLoaded(); }
        // Adds what's in a file where the Scene view looks
        void placeInView(const std::string& path);
        // Something was put in the scene, which may still have to be painted
        void noteAdded(objects::Id id);
        // One of the project's, with the computer's own program for them
        void openFolder(const std::string& path);
        // Says in the log where a file is named
        void logUses(const std::string& path);
        // Asks for a name, and then runs a command with it, after what it's to start with, such as a folder
        void askName(const std::string& title, const std::string& command, const std::string& start = {}, const core::Data& given = {});
        // Asks whether to go on, and then runs some commands
        struct Planned
        {
            std::string command;
            core::Data given;
        };
        void askFirst(const std::string& title, const std::string& text, const std::string& button, std::vector<Planned> orders);
        // Asks first, saying what still uses them
        void askToDelete(const std::vector<std::string>& paths);

        // Runs a command for a menu or a button, saying why in the log if it fails. It asks first if changes would be lost.
        void use(std::string_view command, const core::Data& given = core::Data::makeGroup());

        const std::vector<std::unique_ptr<Window>>& getWindows() const { return mWindows; }
        Window* find(std::string_view title) const;
        // Opens it, or brings it to the front
        void show(Window& window);
        // The same, as a tab beside another one unless it has had a place of its own before
        void showBeside(const std::string& title, const std::string& other);

        // In WorkspaceCommands.cpp. Whose work the windows are set out for, or nothing until someone has said what they do.
        std::optional<Role> getWorkspace() const { return mWorkspace; }
        // As they were left there, from the next frame
        void openWorkspace(Role role);
        // Something that somebody has to see to
        struct Waiting
        {
            std::string path; // Of the thing, or empty when it isn't there yet
            std::string name;
            std::string what; // Such as "needs moves", or what was asked for
            bool isAsked = false;
        };
        std::vector<Waiting> listWaiting(Role role) const;
        // Draws a line around that window, for this frame or as long as that
        void pointOut(const std::string& title, float seconds = 0.0f);

        // Where every window is, to go back to with useLayout()
        core::Data describeLayout() const;
        void useLayout(const core::Data& layout);

    private:
        friend struct EditorTester; // Which draws it without a window, in tests/EditorTester.h
        friend struct BuildTester; // The same for building, in tests/EditorBuildTests.cpp
        friend struct PackageTester; // And for packages, in tests/EditorPackageTests.cpp

        // A command that was started, whose end is still to come
        struct Unfinished
        {
            int id = 0; // Of the request it's for, or 0 when nobody asked to be told
            std::string command;
            core::Data started;
        };

        // A picture of the editor that's still to be taken
        struct Capture
        {
            std::string path;
            std::string title; // The window's, or empty for all of them
            int largest = 0; // In pixels, or 0 for as it is
            int frames = 0; // It has waited for
            bool wasClosed = false;
            std::vector<std::string> seen; // Windows that were before, so those it covers can be brought back
            std::string focused; // The window that had the keyboard
            bool isShot = false; // Drawn for it alone, rather than taken from the window
            bool isTaken = false;
            std::optional<core::Result<core::Data>> outcome{}; // Once it has been saved
        };

        // A picture of the scene that's being drawn, which takes a few frames to settle
        struct Shot
        {
            std::string path; // Of its Capture
            engine::Camera3D camera{};
            int width = 0;
            int height = 0;
            bool hasGrid = false;
            engine::SurfaceView part = engine::SurfaceView::LIT;
            int framesLeft = 0;
        };

        // How the open project's code is coming along
        struct Build
        {
            bool isAutomatic = true; // Whenever code is saved
            bool isAskedFor = false; // The one that's going on
            bool isWaiting = false; // There's new code to use once the game stops
            bool hasFailed = false;
            bool hasBuilt = false; // At least once since the project was opened
            std::int64_t codeTime = std::numeric_limits<std::int64_t>::min(); // Of the newest code that a build was started for
            std::string component{}; // To add to those once it's there
            Edits::Ids receivers{};
        };

        // A command that waits for an answer
        struct Asked
        {
            std::string title;
            std::string command;
            core::Data given = core::Data::makeGroup();
            std::string name; // Being typed
            bool isNew = false; // It hasn't been asked yet
            std::string start{}; // Of the name, which isn't typed
        };

        // Something that's being asked for, or answered
        struct Asking
        {
            std::string title{};
            Request request{};
            bool isAnswer = false;
            bool isNew = false; // It hasn't been shown yet
        };

        // Commands that do, all at once
        struct Doubt
        {
            std::string title;
            std::string text;
            std::string button;
            std::vector<Planned> orders;
            bool isNew = false;
        };

        [[nodiscard]] bool open();
        void makeWindows();
        // One made by the editor or a game. It's left out when its title is taken.
        void addWindow(std::unique_ptr<Window> pWindow);
        void loadState();
        void saveState();

        // In WorkspaceCommands.cpp
        void addWorkspaceCommands();
        void addTaskCommands();
        void addAskingCommands();
        // Before a frame: puts the windows where they're to be from then on
        void settleLayout();
        void drawPointed();
        // A tab for each. The name of one that was pressed, or empty.
        std::string drawWorkspaces() const;

        // In EditorCommands.cpp
        void addCommands();
        void addPlayCommands();
        void addMakingCommands();
        void addPauseCommands();
        void addProjectCommands();
        void addWindowCommands();
        void addLayoutCommands();
        core::Data describeStatus() const;
        // With the open scene as it is, saved or not
        void startPlaying(bool isWhole = false); // The open scene, or the game as players have it
        // Lets the game have the scenes that are open
        void prepareToPlay();

        // In ConnectCommands.cpp
        void addConnectCommands();
        void addVrCommands();
        core::Result<core::Data> connectGame(bool isOnDevice);
        std::optional<core::Result<core::Data>> finishConnecting() const;
        core::Data describeConnection() const;
        // Once a frame, with whether there was one before it
        void updateConnection(bool wasRemote);
        // Such as "Paused", for the corner of the window
        std::string describeState() const;
        std::string describeVr() const; // Follows the state, and is empty when it has nothing to say

        // In StageCommands.cpp
        void addStageCommands();
        // By its path, or only its name when nothing else has the same
        core::Result<std::string> findAsset(const std::string& name) const;
        core::Result<core::Data> openStage(const std::string& view, const std::string& name);
        // After it has stopped
        void finishStage();
        core::Data describeStage();
        core::Result<core::Data> changeFeel(const core::Data& given);
        core::Result<core::Data> makeStage(const std::string& name, const std::string& from);
        // In the scene, going back to that
        core::Result<core::Data> placeStaged();

        // In EditorBuilds.cpp
        void addBuildCommands();
        void addCodeCommands();
        void updateBuild();
        void onBuildFailed();
        // Swaps in the new code, starting the game again if it was playing
        void takeBuild();
        // When there's newer code than what's in use, if that's switched on
        void buildWhenSaved();
        void addWaitingComponent();
        // Of the open project, once it has ended
        std::optional<core::Result<core::Data>> finishBuild(bool isOnlyOpening) const;
        // Closes the editor, and builds it along with the project before it opens again
        core::Result<core::Data> rebuildEditor();
        void showRebuildMistakes();
        void drawBuildButton();

        // In SceneCommands.cpp
        void addSceneCommands();
        void addEditCommands();
        void addObjectCommands();
        void addChosenCommands();
        void addComponentCommands();
        core::Result<core::Data> withNamed(const core::Data& given, const std::function<Edits::Outcome(Edits&, const Edits::Ids&)>& act);
        core::Result<core::Data> describeObject(const core::Data& given);
        core::Result<core::Data> setValue(const core::Data& given);

        // In GlobalCommands.cpp
        struct Spot
        {
            bool isGlobal = false;
            objects::Id parent{}; // Or none, for outside all others
        };
        core::Result<Spot> findSpot(const std::string& name);
        void addGlobalCommands();
        // Opens the one that the settings name, whenever that changes
        void followGlobal();
        // Has the settings name it where it is now, if it was moved. Whether it was.
        [[nodiscard]] bool moveGlobal(const std::string& from, const std::string& to);
        // Has the objects of the game be the ones to change while it plays, with the same ones chosen
        void followPlayed();
        core::Result<core::Data> goBack(bool isUndo);
        OpenScene& getSceneWith(objects::Id id);
        core::Data nameObject(const objects::GameObject& object);
        core::Data nameObjects(const Edits::Ids& ids);
        [[nodiscard]] bool isAllSaved() const { return mScene.isSaved() && mGlobal.isSaved(); }
        // What that would lose, such as "yard has changes that aren't saved", or empty
        std::string findLosses(const Command& command, const core::Data& given) const;

        // In ValueCommands.cpp
        void addValueCommands();
        objects::World* findValueWorld();
        core::Data describeValue(const ShownValue& value);
        core::Result<core::Data> setNamedValue(const std::string& name, const std::string& text);
        core::Result<core::Data> forgetValues(const core::Data& given);

        // In EventCommands.cpp
        void addEventCommands();
        core::Data describeEvent(const ShownEvent& event);
        core::Result<core::Data> listActions(const core::Data& given);
        core::Result<core::Data> actOn(const core::Data& given);
        // In HistoryCommands.cpp
        void addHistoryCommands();
        core::Result<core::Data> listHistory(const core::Data& given);
        core::Result<core::Data> changeStops(const core::Data& given);
        core::Result<core::Data> makeHappen(const core::Data& given, objects::HandAct::Kind kind);
        core::Result<core::Data> rewindToEvent(const core::Data& given);
        // One of an object's, by what it's called there
        core::Result<objects::Id> findLink(objects::Id object, const std::string& name);
        void loadStops(const core::Data& data);
        core::Data saveStops() const;
        // In LinkCommands.cpp
        void addLinkCommands();
        core::Result<core::Data> listLinks(const core::Data& given);
        core::Result<core::Data> addLink(const core::Data& given);
        // Those parts, and what they're instead of
        core::Result<std::vector<EventChart::Part>> putLinks(Edits& edits, const LinkWish& wish, std::vector<Edits::Part> parts);

        // In ConflictCommands.cpp
        void addConflictCommands();
        core::Result<core::Data> listConflicts();
        core::Result<core::Data> settleConflicts(const core::Data& given);
        // Once in each copy of the project, if Git keeps it and doesn't merge scenes yet
        void offerGit();

        // In PlayChangeCommands.cpp
        void addPlayChangeCommands();
        void addRewindCommands();
        // After the player has gone to another moment: does again what was changed by hand since, and says where it is
        core::Data finishRewind();
        core::Data describeRewind() const;
        // Keeps what was changed in a world that the game is about to let go of
        void notePlayChanges(const Edits& edits);
        // Leaves out what's the same in the scene, such as a value that was put back, before any are kept
        void dropPointless(PlayChanges& changes);
        ShownChange describeChange(const PlayChange& change, const objects::SceneNames& names);
        // Why nothing can be put in the file it's from, or empty
        std::string findFileProblem(const PlayChange& change);
        std::string nameChanged(const PlayChange& change) const;
        void showChanges(const PlayChanges& changes);
        // What points at something that isn't there, in both
        std::vector<std::string> listLost();
        core::Result<std::vector<std::size_t>> readWhich(const std::string& text);
        core::Data describePlayChanges();
        core::Result<core::Data> keepNamedChanges(const std::string& which);
        core::Result<core::Data> forgetChanges(const std::string& which);
        void drawChangesButton();

        // In SearchCommands.cpp
        void addSearchCommands();
        void findCommands(const std::vector<std::string>& words, std::vector<Found>& found) const;
        static void findTasks(const std::vector<std::string>& words, std::vector<Found>& found);
        void findObjects(const std::vector<std::string>& words, std::vector<Found>& found);
        void findFiles(const std::vector<std::string>& words, std::vector<Found>& found) const;
        // Puts a command that's typed out with what it's given before the others
        void readTyped(const std::vector<std::string>& words, std::vector<Found>& found) const;

        // In PrefabCommands.cpp
        void addPrefabCommands();
        core::Result<objects::Id> findOne(const core::Data& given, bool isForFile);
        core::Result<core::Data> makePrefab(const core::Data& given);
        core::Result<core::Data> changePrefab(const core::Data& given, bool isApplied);

        // In AssetCommands.cpp
        void addAssetCommands();
        void addFileCommands();
        std::vector<ProjectFiles::Open> describeOpen();
        core::Result<core::Data> moveAsset(const std::string& from, const std::string& to);
        core::Result<core::Data> removeAsset(const core::Data& given);
        core::Result<core::Data> openAsset(const core::Data& given);
        core::Result<core::Data> placeAsset(const core::Data& given);

        // In ImportCommands.cpp
        void addImportCommands();
        void addFollowCommands();
        // In ModelCommands.cpp
        void addModelCommands();
        // The model that's asked about, or why there's none
        core::Result<std::string> findModel(const core::Data& given, bool isMove);
        // Either of the two after it, or what lets finishAbout() do that once the model has been read
        core::Result<core::Data> startAbout(const core::Data& given, bool isMove);
        std::optional<core::Result<core::Data>> finishAbout(const core::Data& started, bool isMove);
        core::Result<core::Data> chooseSurface(const core::Data& given);
        core::Result<core::Data> chooseMove(const core::Data& given);
        core::Result<core::Data> chooseLender(const std::string& path, const std::string& from, const std::string& without);
        core::Result<core::Data> browseFiles();
        core::Result<core::Data> importAsset(const core::Data& given);
        std::optional<core::Result<core::Data>> finishImport(const core::Data& started);
        core::Result<core::Data> chooseAbout(const core::Data& given);
        core::Data describeImport(const std::string& path);

        // In LibraryCommands.cpp
        void addLibraryCommands();
        void addThingCommands();
        void addPartCommands();
        void addRequestCommands();
        std::string findThingProblem(const std::string& path) const;
        core::Result<std::vector<std::string>> readKinds(const std::string& text) const;
        core::Result<core::Data> listThings(const core::Data& given);
        core::Result<core::Data> changeCategory(const core::Data& given);
        core::Data describeThing(const Thing& thing) const;
        core::Data describeRequest(const Request& request) const;
        // Either of them once what it needs has been read. Brings in a file from anywhere else first.
        core::Result<std::string> findOrBring(const std::string& file, const Thing& thing, bool isArt);
        core::Result<core::Data> startAdding(const core::Data& given);
        std::optional<core::Result<core::Data>> finishAdding(const core::Data& started);
        core::Result<core::Data> setInThing(const core::Data& given);
        core::Result<core::Data> changeLine(const core::Data& given, bool isDropped);
        core::Result<core::Data> addRequest(const core::Data& given);
        core::Result<const Request*> findRequest(const std::string& text) const;

        // In SoundCommands.cpp
        using SoundChange = std::function<SoundDraft::Done(SoundDraft& draft, const core::Data& given)>;
        void addSoundCommands();
        void addSoundEdits();
        void addSoundTracks();
        void addSoundPlaying();
        void addSoundEdit(const char* pName, const char* pHelp, std::vector<Argument> arguments, const SoundChange& act);
        core::Result<SoundFiles::Open*> findSound(const core::Data& given);
        core::Data describeSound(const SoundFiles::Open& sound) const;
        core::Result<core::Data> openSound(const std::string& path);
        core::Result<core::Data> makeSound(const core::Data& given);
        core::Result<core::Data> saveSound(SoundFiles::Open& sound);
        core::Result<core::Data> saveSounds(const core::Data& given);
        core::Result<core::Data> changeSound(const core::Data& given, const SoundChange& change);
        core::Result<core::Data> showSound(const core::Data& given);
        SoundWindow& getSoundWindow();

        // In EffectCommands.cpp
        using EffectChange = std::function<EffectDraft::Done(EffectDraft& draft, int layer, const core::Data& given)>;
        void addEffectCommands();
        void addEffectEdits();
        core::Result<EffectFiles::Open*> findEffect(const core::Data& given);
        core::Data describeEffect(const EffectFiles::Open& effect) const;
        core::Result<core::Data> openEffect(const std::string& path);
        core::Result<core::Data> makeEffect(const core::Data& given);
        core::Result<core::Data> saveEffects(const core::Data& given);
        core::Result<core::Data> changeEffect(const core::Data& given, const EffectChange& change);
        core::Result<core::Data> showEffect(const core::Data& given);
        // In ShaderCommands.cpp
        void addShaderCommands();
        core::Result<core::Data> makeShader(const core::Data& given);
        core::Result<core::Data> makeColorTable(const core::Data& given);
        core::Result<core::Data> chooseCamera();
        // Gives what's chosen a ready-made one, which is made if it isn't there yet
        void startShader(const std::string& like, const std::string& component);
        // In DrawingCommands.cpp
        void addDrawingCommands();
        // The one that a command names, opening it if it has to, or the one in front
        core::Result<Drawings::Drawing*> findDrawing(const core::Data& given);
        core::Result<core::Data> changeDrawing(const core::Data& given, const std::function<Artwork::Done(Artwork&)>& act);
        core::Data describeDrawing(const Drawings::Drawing& drawing) const;
        core::Result<core::Data> openDrawing(const std::string& path);
        core::Result<core::Data> makeDrawing(const core::Data& given);
        core::Result<core::Data> saveDrawings(const core::Data& given);
        core::Result<core::Data> convertDrawing(const core::Data& given);
        core::Result<core::Data> showDrawing(const core::Data& given);
        core::Result<core::Data> exportDrawing(const core::Data& given);
        // In DrawingEdits.cpp
        using DrawingChange = std::function<Artwork::Done(Artwork& artwork, const core::Data& given)>;
        // For a command that goes to the layer and frame it names, and then does that
        std::function<core::Result<core::Data>(const core::Data&)> runOnDrawing(const DrawingChange& change);
        void addLayerCommands();
        void addPaintCommands();
        core::Result<core::Data> changePalette(const core::Data& given);

        // In WorldCommands.cpp
        void addWorldCommands();
        void addSurfaceCommands();

        // In PathCommands.cpp
        void addPathCommands();

        // In TileCommands.cpp
        void addTileCommands();
        void addPainterCommands();
        // By its object's name, or the one that's painted now
        core::Result<objects::Tiles*> findTileLayer(const std::string& name);
        // The drawing that a command names, or that of a layer
        core::Result<std::string> findTileFile(const core::Data& given);
        core::Result<core::Data> changeTileChoices(const std::string& path, const std::function<core::Result<bool>(engine::TileChoices& tiles)>& change);
        core::Result<core::Data> cutTiles(const core::Data& given);
        core::Result<core::Data> makeTiles(const core::Data& given);
        core::Result<core::Data> useTiles(const core::Data& given);
        // Paints some ground in a level that has just been made, and saves it
        core::Result<core::Data> startLevel();
        // Has the mouse paint on it from now on, with something that it has
        void startPainting(const objects::Tiles& layer);
        core::Data describeTileLayer(const objects::Tiles& layer);
        core::Result<core::Data> readTiles(const core::Data& given);
        core::Result<core::Data> paintTiles(const core::Data& given, bool isErased);
        core::Result<core::Data> shapeTile(const core::Data& given);
        core::Result<core::Data> joinTiles(const core::Data& given);

        // In PackageCommands.cpp
        void addPackageCommands();
        void addPackageListing();
        void addPackageSources();
        // Once a frame
        void followPackages();
        core::Result<core::Data> startPackages(const core::Data& given, bool isUpdate);
        std::optional<core::Result<core::Data>> finishPackages(const core::Data& started) const;
        core::Result<core::Data> removePackage(const core::Data& given);
        core::Data describePackage(const AddedPackage& added) const;
        core::Data describeOffer(const PackageOffer& offer) const;
        core::Result<core::Data> findPackages(const std::string& text) const;
        core::Result<core::Data> describePackageNamed(const std::string& name) const;
        // Why the files in there can't be replaced or taken away right now, or empty
        std::string findOpenProblem(const std::string& path);
        void closeInside(const std::string& path);
        // In PackageMaking.cpp
        void addPackageMaking();
        // Paths or names, with commas between them
        core::Result<std::vector<std::string>> readChosen(const std::string& text) const;
        core::Result<core::Data> gatherPackage(const std::string& text) const;
        core::Result<core::Data> makePackage(const core::Data& given);
        core::Result<core::Data> putMade(const std::string& staged, const std::string& to, const std::string& before);
        std::optional<core::Result<core::Data>> finishPacking() const;

        // In ReleaseCommands.cpp
        void addReleaseCommands();
        core::Result<core::Data> startRelease(const std::string& name);
        void updateRelease();
        std::optional<core::Result<core::Data>> finishRelease() const;

        // In SettingsCommands.cpp
        void addSettingsCommands();
        core::Result<core::Data> listSettings(const std::string& search) const;
        core::Result<core::Data> changeSetting(const core::Data& given);
        // Now and then, in case its file was changed outside the editor
        void readDetails(float dt);
        core::Result<core::Data> changeDetail(const std::string& what, const std::string& text);

        // In EditorRequests.cpp
        void answerRequests();
        void finishRequests();
        void answer(const Listener::Request& request);
        void stopListening();

        // In EditorCaptures.cpp
        void addCaptureCommands();
        core::Result<core::Data> startCapture(const std::string& title, const core::Data& given);
        core::Result<core::Data> captureGame(const core::Data& given);
        void addShotCommand();
        core::Result<core::Data> captureScene(const core::Data& given);
        // One after another
        void drawShots();
        // The next of the windows that wait to be in front. Says whether there was one.
        [[nodiscard]] bool bringForward();
        // Brings what's wanted to the front. Whether this frame's picture is needed.
        [[nodiscard]] bool updateCaptures();
        void takeCapture(const engine::Image& picture);
        void saveCapture(Capture& capture, engine::Image picture);
        // With what writes it in the background
        void saveCapture(Capture& capture, const std::function<core::Result<core::Data>()>& write);
        std::optional<core::Result<core::Data>> finishCapture(const core::Data& started);
        // Where one goes when nobody has said
        std::string nameCapture(const std::string& what);

        // In AroundCaptures.cpp
        void addAroundCommand();
        core::Result<core::Data> captureObject(const core::Data& given);
        // Those that are on, with all that's inside them
        std::vector<const objects::GameObject*> findSeen(const Edits::Ids& ids);
        // For the next side, and before the first of them
        void aimAround(AroundCapture& around, const std::vector<const objects::GameObject*>& wanted);
        void drawAround();
        // Saves them all, unless there was a problem
        void endAround(const std::string& problem);

        // In EditorProjects.cpp
        void updateProject();
        void switchProject(const Project& project);
        [[nodiscard]] bool loadGame();
        void addGameWindows();
        // Before the game's code changes. What they'd keep is kept.
        void removeGameWindows();
        void keepGameWindows();
        // The one that was open last, or the project's first
        void openLastScene();
        void updateScene();
        // Has the canvases that something is chosen on be seen, even if they're hidden. Whether that changed any.
        [[nodiscard]] bool lookIntoCanvases();
        void showTitle();
        void drawProjectMenu();
        void drawSceneMenu();

        void updateFrame();
        // Follows what changes in the project, and takes what's dropped on the window
        void updateFiles();
        // From other programs. Those let go of over the card are for what it shows.
        void takeFiles(const std::vector<std::string>& files, bool isDropped);
        // Files that the editor itself wrote to
        void noteWritten(const std::vector<std::string>& paths);
        void drawFrame();
        void drawMenus();
        void drawLayoutMenu();
        void drawToolbar();
        void drawPlayButtons();
        void drawStatus();
        void drawDocks();
        // Has the windows in front that a workspace begins with, and then what somebody has asked for already
        void chooseFront();
        void drawWindow(Window& window);
        void drawTabMenu(const Window& window);
        core::Result<core::Data> takeOut(const core::Data& given); // A window, from among the others
        std::array<float, 4> findRoomToFloat(const Window& window) const; // On another monitor, or else beside where it is
        static void placeBeside(const std::string& title, const std::string& other);
        void runShortcuts();

        // In EditorQuestions.cpp
        void drawQuestions();
        void drawNaming();
        void drawUnsaved();
        void drawDoubt();
        void drawAsking();

        Workplace mWorkplace;
        std::string mFolder; // Where the editor keeps layouts and what was open
        std::vector<Project> mProjects;
        const Project* mpProject = nullptr; // Of those, or null when none is open
        float mSinceDetails = 0.0f; // Since its file was looked at
        std::int64_t mDetailsTime = 0; // When that was written
        std::string mNextProject; // To open before the next frame
        engine::HostWindow mHost;
        GameCode mCode;
        Builder mBuilder;
        ReleaseMaker mReleaseMaker;
        Build mBuild;
        Player mPlayer;
        GameLink mLink; // To a game that runs by itself
        std::string mConnectTrouble; // Why there's none the last time, or empty
        OpenScene mGlobal; // Before the scene, which points at it
        OpenScene mScene;
        std::string mGlobalPath; // The file that the settings name for it, once it has been opened
        ProjectFiles mFiles;
        Packages mPackages{ mFiles, mWorkplace, mFolder + "/packages" };
        MadePackage mMadePackage;
        Importer mImporter; // Of those
        Drawings mDrawings{ mFiles, mImporter };
        EffectFiles mEffects{ mFiles };
        SoundFiles mSounds{ mFiles };
        SongFiles mSongs{ mFiles };
        std::string mBrushFile; // The drawing that what's painted with is from
        TilePainter mPainter{ mFiles, [this](objects::Id id) -> Edits& { return getEditsWith(id); } };
        WorldPainter mWorldPainter;
        Stage mStage{ mPlayer, mImporter, mFiles };
        HandedInput mHandedInput;
        ProjectSettings mSettings;
        Library mLibrary{ mFiles, mImporter, { .onChanged = [this](const std::vector<std::string>& paths) { noteWritten(paths); }, .findProblem = [this](const std::string& path) { return findThingProblem(path); }, .pControls = &mSettings.getControls() } };
        engine::SavedValues mSaved; // What the game does, while it's stopped
        std::vector<std::string> mChangedFiles; // That the scene is still to be told of
        Edits mPlayEdits; // Of the game's objects, while it plays
        Edits mPlayGlobalEdits;
        PlayChanges mPlayChanges; // Without those that are still in the history of those two
        std::vector<ShownChange> mShownChanges;
        std::string mShownChangesFor; // What those were found in, to find them again once that's different
        std::unique_ptr<objects::SceneNames> mpSceneNames; // Of the scene then
        std::string mSceneNamesFor;
        std::string mShownTitle;
        int mShownVersion = -1; // Of the scene, in the Game window while nothing plays
        std::string mChosenEvent;
        std::vector<objects::EventHistory::Stop> mStops; // That pause the game
        objects::Id mShownComponent{};
        LogKeeper mLog;
        Commands mCommands;
        Listener mListener;
        std::vector<Unfinished> mUnfinished;
        std::vector<Capture> mCaptures;
        std::vector<Shot> mShots;
        std::vector<std::unique_ptr<AroundCapture>> mAround; // After those
        std::unique_ptr<SceneRenderer> mpShotRenderer; // While there are any, and for a moment after
        int mShotsRested = 0; // Frames since the last one
        engine::Loader mSaver; // Of those
        std::vector<std::string> mShownNext; // Windows to bring in front, one a frame
        Layouts mLayouts;
        std::vector<std::unique_ptr<Window>> mWindows; // The editor's own, then the game's
        std::size_t mOwnWindows = 0;
        std::size_t mOwnCommands = 0;
        core::Data mKept; // What the windows of each project should still know, by its target
        std::string mNextPlaces; // Of the windows, for before the next frame
        std::optional<Role> mWorkspace{};
        core::Data mWorkspaces = core::Data::makeGroup(); // The layouts that the others were left with
        std::optional<core::Data> mNextLayout; // Of the one to go to
        struct Pointed
        {
            std::string title;
            float seconds = 0.0f;
        };
        Pointed mPointed;
        core::Data mLastScenes; // Which one each project had open, by its target
        Asked mNaming;
        Asked mUnsaved; // For what would lose changes
        Doubt mDoubt;
        Asking mAsking;
        std::optional<Role> mAskedBy{}; // Whoever asked last, as it's mostly the same person
        SearchBox mSearch;
        std::vector<std::string> mUsed; // Keys of what was found there, the last first
        bool mNeedsFirstLayout = false;
        bool mHasOfferedGit = false;
        bool mIsClosing = false;
    };

    // The whole program: opens the editor with a project, and gives what main() should return
    int runEditor(const std::string& project);
}
