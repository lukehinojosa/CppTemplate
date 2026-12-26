#pragma once

#include <cstdint>
#include <memory>
#include <string>
#include <utility>
#include <vector>

#include <imgui.h>

#include <engine/Audio.h>
#include <engine/Camera.h>
#include <engine/ModelChoices.h>
#include <engine/Picking.h>
#include <engine/SpriteSheet.h>
#include <objects/World.h>

#include "SceneRenderer.h"
#include "editor/FileFacts.h"

namespace editor
{
    // A file as it will be in a game: a drawing playing its moves, a model to look at from all sides, or a sound to hear
    class ImportPreview
    {
    public:
        ImportPreview() = default;
        ~ImportPreview();
        ImportPreview(const ImportPreview&) = delete;
        ImportPreview& operator=(const ImportPreview&) = delete;

        // Once a frame while it's seen, outside of any drawing. The path is the project's, and the file a whole one. It's
        // read again when the stamp is another, but for a model, which does so by itself. Then the reloads are more.
        void update(const std::string& path, const std::string& file, std::int64_t stamp, int reloads, float dt);
        // Fills the room there is
        void draw(ImVec2 size, const FileFacts& facts);
        void stop();

        // Which of its moves plays, by its name in the file
        void play(const std::string& move);
        const std::string& getMove() const { return mMove; }
        // How far into it, in seconds
        double getSeconds() const { return mSeconds; }

        // Has a model's surfaces look otherwise until it's read again, with one of them lit up when there's a name
        void wear(const std::vector<engine::SurfaceChoices>& surfaces, const std::string& lit);
        // The surface that was pressed since the last time it was asked, or empty
        std::string takePressed() { return std::exchange(mPressed, {}); }

    private:
        void update(const engine::Model& model, float dt);
        // Has a drawing's move start over when it's done
        void goRound();
        // As much as any of what it plays takes up
        void frame(const engine::Model& model);
        engine::Camera3D aim() const;
        void press(ImVec2 from);
        void drawTime(const FileFacts& facts);
        void read(const std::string& path, const std::string& file);
        void readModel(const std::string& path);
        void drawModel();
        void drawSprite(ImVec2 from, ImVec2 size);
        void drawMoves(const FileFacts& facts);
        void drawSound(ImVec2 from, ImVec2 size, const FileFacts& facts);
        // One frame, as large as fits
        void drawFrame(ImVec2 from, ImVec2 size, int frame) const;
        // By its name in the file, or -1
        int findMotion(const std::string& from) const;
        // Of a move, after it has played for so long
        int findFrame(int motion, double seconds) const;

        std::string mPath;
        std::int64_t mStamp = 0;
        FileFacts::Sort mSort = FileFacts::Sort::OTHER;
        double mSeconds = 0.0; // It has played for
        double mClock = 0.0; // The same for all the small ones
        std::string mMove;

        engine::SpriteSheet mSheet;
        bool mIsDrawn = false; // That there's something in the sheet

        std::unique_ptr<objects::World> mpWorld; // With only the model in it
        SceneRenderer mRenderer;
        ImVec2 mSize{}; // That its picture is wanted in
        ImVec2 mTurn = { 0.6f, 0.35f }; // From where it's looked at, in radians
        int mFramesLeft = 0; // Until its light has settled
        engine::Box mAround{}; // What of it there is to see
        bool mIsFramed = false;
        int mReloads = 0;
        bool mIsPaused = false;
        std::string mWorn; // By what wear() was given last
        std::string mPressed;

        engine::AudioManager mAudio;
        bool mHasSound = false;
    };
}
