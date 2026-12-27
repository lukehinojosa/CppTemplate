#pragma once

#include <functional>
#include <memory>
#include <optional>
#include <string>
#include <vector>

#include <core/Result.h>
#include <engine/LayeredPicture.h>
#include <engine/Texture.h>

#include "Strokes.h"

namespace editor
{
    // What a stroke is drawn with
    struct Brush
    {
        engine::Color color = engine::BLACK; // See-through to rub out
        int size = 1; // Across, in pixels
        bool isRound = false;
        bool isMirroredAcross = false; // Drawn on the other half as well, left and right
        bool isMirroredDown = false;
    };

    // A drawing that's being changed, one step at a time, any of which can be undone. All that the pixel editor and its commands
    // do is done here.
    class Artwork
    {
    public:
        using Picture = engine::LayeredPicture;
        using Done = core::Result<bool>; // Or why it can't be

        explicit Artwork(Picture picture);

        const Picture& getPicture() const { return mPicture; }
        // Another each time it looks different
        int getVersion() const { return mVersion; }
        // All of the drawing that looks different since then
        Picture::Part findChanged(int version) const;

        // Which layer and frame are drawn on
        int getLayer() const { return mLayer; }
        int getFrame() const { return mFrame; }
        void choose(int layer, int frame);
        const Picture::Layer& getChosenLayer() const { return mPicture.layers[(std::size_t)mLayer]; }
        // Why nothing can be drawn there, or empty
        std::string findProblem() const;

        [[nodiscard]] bool isSaved() const { return mState == mSavedState; }
        void noteSaved() { mSavedState = mState; }
        [[nodiscard]] bool canUndo() const { return !mUndo.empty(); }
        [[nodiscard]] bool canRedo() const { return !mRedo.empty(); }
        // What would be, such as "Fill"
        const std::string& getUndoName() const;
        const std::string& getRedoName() const;
        [[nodiscard]] bool undo();
        [[nodiscard]] bool redo();

        // Shows what a stroke would do instead of the last one that was shown, until it's kept or dropped. Only inside what's
        // selected, if anything is.
        [[nodiscard]] Done showStroke(const std::vector<Dot>& dots, const Brush& brush);
        // The same for all of some pixels
        [[nodiscard]] Done showFill(const Mask& where, engine::Color color);
        // Another drawing in place of it, as one step
        void replace(Picture picture, const std::string& name);
        // Everything that was shown is one step to undo
        void keep(const std::string& name);
        void drop();
        // Joined pixels of the layer that look like one of them, or any of them
        Mask findAlike(Dot start, bool isJoined) const;
        // As the whole frame looks there, with nothing there being see-through
        engine::Color getColor(Dot dot) const;

        const Mask& getSelected() const { return mSelected; }
        [[nodiscard]] bool hasSelected() const { return !mSelected.isEmpty(); }
        enum class Selecting
        {
            ONLY,
            MORE, // With what was before
            LESS // Taken out of that
        };
        void select(const Mask& mask, Selecting how = Selecting::ONLY);
        void selectAll();
        // The other way round
        void selectOthers();
        // What's selected of the layer, or all of the frame's. Empty when that's nothing.
        engine::Image copySelected(Dot& corner) const;
        [[nodiscard]] Done clearSelected();
        // Goes in the layer, and is selected so that it can be moved
        [[nodiscard]] Done paste(const engine::Image& picture, Dot corner);
        // Shows what's selected, or the layer's part of the frame, that far from where it is until it's kept or dropped
        [[nodiscard]] Done showMoved(int x, int y);

        // What's selected or else the layer's part of the frame
        [[nodiscard]] Done turn(Turn how);
        // Every layer of every frame
        [[nodiscard]] Done turnAll(Turn how);
        // How much of it there's room for, with what's there staying at one of nine places, each from 0 to 2
        struct Anchor
        {
            int x = 1;
            int y = 1;
        };
        [[nodiscard]] Done setSize(int width, int height, Anchor anchor);
        // The drawing itself, to so many pixels
        [[nodiscard]] Done stretch(int width, int height);

        // In ArtworkLayers.cpp. Over the chosen one, which it then is.
        void addLayer(const std::string& name);
        void copyLayer();
        [[nodiscard]] Done removeLayer();
        // Past the one above or below, with all that's in it if it's a group
        [[nodiscard]] Done moveLayer(bool isUp);
        // Into the one below
        [[nodiscard]] Done joinLayer();
        void renameLayer(int layer, const std::string& name);
        void setLayerFlag(int layer, unsigned int flag, bool isOn);
        void setLayerLook(int layer, int strength, int mixing);

        // After the chosen one, which it then is: as that one is, or empty. Moves that end there get longer.
        [[nodiscard]] Done addFrame(bool isCopy);
        // A copy that changes along with the chosen one, on its layer only
        [[nodiscard]] Done linkCel(int from, int to);
        // Has the chosen one no longer do that
        [[nodiscard]] Done unlinkCel();
        [[nodiscard]] Done removeFrames(int from, int to);
        [[nodiscard]] Done moveFrame(int from, int to);
        void setMilliseconds(int from, int to, int milliseconds);

        // Frames with a name, which the game plays by it
        [[nodiscard]] Done addMove(const std::string& name, int from, int to, Picture::Tag::Direction direction = Picture::Tag::Direction::FORWARD, int repeats = 0);
        [[nodiscard]] Done changeMove(std::size_t move, const Picture::Tag& to);
        void removeMove(std::size_t move);
        int findMove(const std::string& name) const; // -1 when there's none

        const std::vector<Picture::PaletteColor>& getPalette() const { return mPicture.getPalette((std::size_t)mFrame); }
        void setPalette(std::vector<Picture::PaletteColor> palette);
        void setPaletteColor(std::size_t place, engine::Color color);
        // Everywhere in the drawing. How many pixels that was.
        std::size_t recolor(engine::Color from, engine::Color to);

    private:
        struct Step
        {
            std::string name;
            Picture picture;
            Mask selected;
            int layer = 0;
            int frame = 0;
            int state = 0;
        };

        // Pixels that were picked up, to be put down in another place without harm to what's below
        struct Lifted
        {
            Picture under; // Without them
            engine::Image pixels;
            Mask mask; // As they were picked up
            Dot corner;
            Dot moved{}; // Since then
            Dot shown{}; // On top of that, until it's kept
        };

        void look() { mVersion++; }
        // Fits what's chosen to what there is
        void settle();
        Step note(const std::string& name) const;
        void restore(Step step);
        // Starts from how it was before anything was shown
        void startOver();
        // Changes the layer's part of the frame, and that of all the frames that are linked to it. What it's given has room for
        // the whole drawing, and where its corner is.
        void change(const std::function<void(Picture::Pixels& pixels, Dot corner)>& act);
        // Only looks for them in that part
        void paint(const Mask& where, const Picture::Part& part, engine::Color color);
        [[nodiscard]] Done showPart(const Mask& where, const Picture::Part& part, engine::Color color);
        engine::Color getLayerColor(Dot dot) const;
        // From the layer
        [[nodiscard]] Done lift();
        void putDown();
        // Has every layer's part of every frame be what it gives, with those that are linked staying so
        using Changing = std::function<void(Picture::Cel& cel, Picture::Pixels& pixels)>;
        void changeAll(const Changing& change);
        [[nodiscard]] bool hasTiles() const;
        // How many there are from that one on, with all that's in it
        int countBlock(int layer) const;
        // Has the layers be these ones, by where they were. Those that aren't there are gone.
        void arrangeLayers(const std::vector<int>& order);
        void arrangeFrames(const std::vector<int>& order);

        Picture mPicture;
        Step mKept; // As it was before anything was shown
        Mask mSelected;
        std::optional<Lifted> mLifted;
        bool mIsShowing = false; // Something that isn't kept yet
        int mLayer = 0;
        int mFrame = 0;
        int mVersion = 0;
        int mPartFrom = -1; // Between these two versions, only that part changed
        int mPartTo = -1;
        Picture::Part mPart{};
        Picture::Part mStroke{}; // Where the last one that was shown is
        int mState = 0; // Which step it's at, each with its own number
        int mSavedState = 0;
        int mLastState = 0;
        std::vector<Step> mUndo;
        std::vector<Step> mRedo;
    };
}
