#pragma once

#include <cstdint>
#include <memory>
#include <string>

#include <imgui.h>

#include <engine/Audio.h>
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
        // read again when the stamp is another.
        void update(const std::string& path, const std::string& file, std::int64_t stamp, float dt);
        // Fills the room there is
        void draw(ImVec2 size, const FileFacts& facts);
        void stop();

        // Which of its moves plays
        void play(const std::string& move) { mMove = move; }

    private:
        void read(const std::string& path, const std::string& file);
        void readModel(const std::string& path);
        void drawModel();
        void drawSprite(ImVec2 from, ImVec2 size);
        void drawMoves(const FileFacts& facts);
        void drawSound(ImVec2 from, ImVec2 size, const FileFacts& facts);
        // One frame, as large as fits
        void drawFrame(ImVec2 from, ImVec2 size, int frame) const;
        // Of a move, after it has played for so long
        int findFrame(int motion, double seconds) const;

        std::string mPath;
        std::int64_t mStamp = 0;
        FileFacts::Sort mSort = FileFacts::Sort::OTHER;
        double mSeconds = 0.0; // It has played for
        std::string mMove;

        engine::SpriteSheet mSheet;
        bool mIsDrawn = false; // That there's something in the sheet

        std::unique_ptr<objects::World> mpWorld; // With only the model in it
        SceneRenderer mRenderer;
        ImVec2 mSize{}; // That its picture is wanted in
        ImVec2 mTurn = { 0.6f, 0.35f }; // From where it's looked at, in radians
        int mFramesLeft = 0; // Until its light has settled

        engine::AudioManager mAudio;
        bool mHasSound = false;
    };
}
