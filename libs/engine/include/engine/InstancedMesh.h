#pragma once

#include <cstddef>
#include <span>
#include <vector>

#include "Color.h"
#include "Math.h"
#include "Mesh.h"

namespace engine
{
    class Lighting;

    // One mesh drawn many times in a single call, such as a forest or a field of rocks. Where each copy goes stays on
    // the GPU, so thousands cost little to draw as long as they don't move. Copies near each other are kept in groups, and
    // groups out of sight are skipped.
    class InstancedMesh
    {
    public:
        struct Copy
        {
            Matrix transform{};
            Color color = WHITE;
        };

        // The lighting must be ready first, and stay for as long as this does
        void load(Mesh mesh, const Lighting& lighting);
        void unload();
        // Draws it for another one from here on, such as for a second view of the same place
        void follow(const Lighting& lighting) { mpLighting = &lighting; }

        void setSurface(const Surface& surface) { mSurface = surface; }
        // Replaces every copy. Sending them to the GPU is the slow part, so avoid doing it every frame.
        void setCopies(const std::vector<Copy>& copies);
        // The same for some thousands that move all the time, which is quicker but tells less of them apart when they're out of sight
        void moveCopies(std::span<const Copy> copies);
        int getCount() const { return mCount; }

        // Anywhere a model could be drawn, lit and shadowed by the Lighting it was loaded with
        void draw() const;

        // For the engine's own files. A few copies, where the top of one of them is now, and the box around them all.
        struct Sway
        {
            Vector3 tip{};
            Box box{};
        };

        // Around every copy, however the wind bends it
        Box getBox() const;
        [[nodiscard]] bool isSwaying() const;
        std::size_t countParts() const { return mParts.size(); }
        Vector3 getPlace(std::size_t part) const { return mParts[part].center; }
        Sway findSway(std::size_t part) const;
        Box getPartBox(std::size_t part) const { return getBox(mParts[part]); }
        // Another number whenever they're others
        unsigned int getVersion() const { return mVersion; }

    private:
        // Copies that follow each other in the buffer, and a ball around them all
        struct Group
        {
            int first = 0;
            int count = 0;
            Vector3 center{};
            float radius = 0.0f;
            Box box{}; // While nothing bends them
            float tallest = 0.0f;
            Matrix sample{}; // One of them
        };

        // Copies in sight that follow each other, so they're drawn together
        struct Run
        {
            int first = 0;
            int count = 0;
        };

        std::vector<Run> findRuns(const Matrix& toPicture, const Matrix& toWorld) const;
        [[nodiscard]] Group makeGroup(const std::vector<Copy>& copies, std::size_t first, std::size_t count, float meshReach) const;
        [[nodiscard]] static Group makeQuickGroup(std::span<const Copy> copies, std::size_t first, std::size_t count, float meshReach);
        static void pack(std::span<const Copy> copies, std::vector<float>& data);
        void keepForRays(std::span<const Copy> copies);
        // Where all of a group could be, however the wind bends it
        Box getBox(const Group& group) const;
        // Points the shader's input to the buffer of copies from this one on, moving on by one for each
        void connectCopies(int first) const;
        void drawCopies(int first, int count) const;

        Mesh mMesh;
        Surface mSurface; // Without its pictures
        const Lighting* mpLighting = nullptr;
        std::vector<Group> mGroups;
        std::vector<Group> mParts; // Smaller ones, for the pages of a shadow map, which don't cover much each
        std::size_t mPartsEach = 1; // In a group
        std::vector<Copy> mCopies; // Only kept where rays can be followed
        std::vector<float> mPacked; // Only for moveCopies()
        unsigned int mBuffer = 0;
        unsigned int mVersion = 0;
        std::size_t mRoom = 0; // Copies that fit in the buffer
        int mLocation = -1;
        int mCount = 0;
        float mTop = 0.0f; // Of the mesh
    };
}
