#pragma once

#include <memory>
#include <string>
#include <string_view>
#include <vector>

#include "Color.h"
#include "Math.h"
#include "Mesh.h"
#include "Playback.h"
#include "Skeleton.h"
#include "Texture.h"
#include "WatchedFiles.h"

namespace core
{
    class Snapshot;
}

namespace engine
{
    struct FileChoices;

    // A picture with the frames of many animations, each with a name. From Aseprite, whose tags name them, or any other
    // picture cut into equal frames. Several SpritePlayers can share one.
    class SpriteSheet
    {
    public:
        struct Frame
        {
            Rectangle part{}; // Of the picture
            Vector2 offset{}; // Where that goes, when the empty edges were cut off
            float seconds = 0.1f;
            Rectangle seen{}; // What of the whole frame has anything drawn in it
        };

        struct Motion
        {
            std::string name;
            std::vector<int> frames; // In the order they're shown
            std::string from{}; // Its name in the file, when it goes by another
            float speed = 1.0f;
            bool goesRound = true; // Rather than once, as a jump does
            bool isOnce = false; // As whoever drew it said
            std::vector<AnimationEvent> marks{}; // At the speed it was drawn at
        };

        // An .aseprite file, a .json exported from one with its picture beside it, or a picture that the editor was told how to
        // cut. All of its frames are a motion called "all" when they have no names.
        [[nodiscard]] bool load(const std::string& path);
        // Frames this size, left to right then top to bottom. Add animations with addMotion().
        [[nodiscard]] bool load(const std::string& picture, int frameWidth, int frameHeight);
        // The first of those in two parts, for a Loader: any thread can read it, then the main one finishes it. The smoothing is
        // for one nobody chose any for.
        [[nodiscard]] bool read(const std::string& path, Smoothing usual = Smoothing::NONE);
        // Between those two, for one drawn with Blend::PREMULTIPLIED
        void multiplyBySolidity();
        [[nodiscard]] bool finish();
        // Loads it again if its files have been edited. One cut into equal frames does that by itself.
        [[nodiscard]] bool reloadIfEdited();

        void addMotion(const std::string& name, int first, int count, float framesPerSecond);

        int findMotion(std::string_view name) const; // -1 when there's none
        const Motion& getMotion(int motion) const { return mMotions[(std::size_t)motion]; }
        int getMotionCount() const { return (int)mMotions.size(); }
        const Frame& getFrame(int frame) const { return mFrames[(std::size_t)frame]; }
        int getFrameCount() const { return (int)mFrames.size(); }
        Vector2 getSize() const { return mSize; } // Of a whole frame
        const Texture& getTexture() const { return mTexture; }
        [[nodiscard]] bool isCrisp() const { return mSmoothing == Smoothing::NONE; }

        // For when it stands in a world. How many of its pixels make a metre there:
        float getPixelsPerMetre() const { return mPixelsPerMetre; }
        static float guessPixelsPerMetre(bool isCrisp) { return isCrisp ? 16.0f : 100.0f; }
        // How long a motion takes, at its own speed
        float getSeconds(int motion) const;
        // Which of its steps it's at then, going round when it's longer than that
        std::size_t findStep(int motion, float seconds) const;
        // Whether there's anything at a pixel of a whole frame, counted from its top left
        [[nodiscard]] bool isSolidAt(int frame, Vector2 pixel) const;
        // One frame's, a metre for each pixel, with the bottom left of the whole frame at the origin. After finish().
        const Mesh& getMesh(int frame) const;

    private:
        [[nodiscard]] bool readDrawing(const std::string& path);
        [[nodiscard]] bool readCut(const std::string& path);
        [[nodiscard]] bool readExport(const std::string& path);
        void cut(int frameWidth, int frameHeight);
        void addAll(); // As one motion, unless they have names
        void addRows(); // As one motion each
        void noteSolid();
        void choose(const FileChoices& choices);

        Vector2 mSize{};
        std::vector<Frame> mFrames;
        std::vector<Motion> mMotions;
        Image mPicture; // Until it's on the graphics card
        Texture mTexture;
        std::vector<bool> mSolid; // Each pixel of the picture
        Vector2 mPictureSize{};
        mutable std::vector<Mesh> mMeshes; // Made as they're asked for
        float mPixelsPerMetre = 16.0f;
        Smoothing mSmoothing = Smoothing::NONE;
        Smoothing mUsual = Smoothing::NONE;
        bool mIsMultiplied = false;
        std::string mPath;
        WatchedFiles mFiles;
    };

    struct SpriteLook
    {
        float scale = 1.0f;
        float angle = 0.0f; // Degrees clockwise
        bool isFlipped = false; // Faces the other way
        Vector2 origin = { 0.5f, 1.0f }; // The part of the frame that goes at the position, such as between their feet
        Color tint = WHITE;
    };

    // Plays a sheet's animations by name, for one character
    class SpritePlayer
    {
    public:
        SpritePlayer() = default;
        explicit SpritePlayer(const SpriteSheet& sheet) : mpSheet(&sheet) {}

        // Nothing changes while the same one is still playing, so it can be called every frame
        void play(const std::string& name, Playback playback = Playback::LOOP);
        void update(double dt);
        void setSpeed(float speed) { mSpeed = speed; }
        // Straight to a moment of it, such as for a still picture
        void setTime(float seconds);
        // The marks that the last update passed
        const std::vector<std::string>& getEvents() const { return mEvents; }
        const SpriteSheet* getSheet() const { return mpSheet; }
        // Of its sheet, or -1 when there's nothing to show
        int getFrame() const;
        void draw(Vector2 position, const SpriteLook& look = {}) const;

        const std::string& getPlaying() const { return mName; }
        [[nodiscard]] bool isFinished() const { return mIsFinished; }
        int getStep() const { return (int)mStep; } // How many frames in it is
        // Whether the last update got to this many frames in, such as for the sound of a footstep
        [[nodiscard]] bool hasReached(int step) const { return mHasMoved && mStep == (std::size_t)step; }

        // All but its sheet, which has to be the same one
        void keep(core::Snapshot& snapshot);

    private:
        [[nodiscard]] bool isStepThere() const;
        void noteMarks(const SpriteSheet::Motion& motion);

        std::vector<std::string> mEvents;
        const SpriteSheet* mpSheet = nullptr;
        std::string mName;
        int mMotion = -1;
        std::size_t mStep = 0;
        float mSeconds = 0.0f; // Into the frame
        float mSpeed = 1.0f;
        Playback mPlayback = Playback::LOOP;
        bool mIsFinished = false;
        bool mHasMoved = false;
        bool mIsFresh = false;
    };
}
