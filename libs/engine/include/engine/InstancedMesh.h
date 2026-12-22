#pragma once

#include <cstddef>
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

        void setSurface(const Surface& surface) { mSurface = surface; }
        // Replaces every copy. Sending them to the GPU is the slow part, so avoid doing it every frame.
        void setCopies(const std::vector<Copy>& copies);
        int getCount() const { return mCount; }

        // Anywhere a model could be drawn, lit and shadowed by the Lighting it was loaded with
        void draw() const;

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
        };

        [[nodiscard]] Group makeGroup(const std::vector<Copy>& copies, std::size_t first, std::size_t count, float meshReach) const;
        // Where all of a group could be, however the wind bends it
        Box getBox(const Group& group) const;
        // Points the shader's input to the buffer of copies from this one on, moving on by one for each
        void connectCopies(int first) const;
        void drawCopies(int first, int count) const;

        Mesh mMesh;
        Surface mSurface; // Without its pictures
        const Lighting* mpLighting = nullptr;
        std::vector<Group> mGroups;
        std::vector<Copy> mCopies; // Only kept where rays can be followed
        unsigned int mBuffer = 0;
        int mLocation = -1;
        int mCount = 0;
    };
}
