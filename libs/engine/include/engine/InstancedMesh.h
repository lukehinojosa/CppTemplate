#pragma once

#include <vector>

#include <raylib.h>

namespace engine
{
    class Lighting;

    // One mesh drawn many times in a single call, such as a forest or a field of rocks. Where each copy goes stays on
    // the GPU, so thousands cost little to draw as long as they don't move.
    class InstancedMesh
    {
    public:
        struct Copy
        {
            Matrix transform{};
            Color color = WHITE;
        };

        // Takes the mesh over, freeing it on unload. The lighting must be ready first.
        void load(Mesh mesh, const Lighting& lighting);
        void unload();

        // Replaces every copy. Sending them to the GPU is the slow part, so avoid doing it every frame.
        void setCopies(const std::vector<Copy>& copies);
        int getCount() const { return mCount; }

        // Anywhere a model could be drawn, lit and shadowed by the Lighting it was loaded with
        void draw() const;

    private:
        // Points the shader's input at this place to the buffer of copies, moving on by one for each
        void connectCopies(unsigned int location);

        Mesh mMesh{};
        Shader mShader{};
        unsigned int mBuffer = 0;
        int mCount = 0;
    };
}
