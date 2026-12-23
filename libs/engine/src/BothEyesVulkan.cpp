#include <algorithm>
#include <vector>

#include <raylib.h>
#include <raymath.h>
#include <rlgl.h>

#include <renderer/BothEyes.h>
#include <renderer/Graphics.h>
#include <renderer/Vulkan.h>

#include "BothEyes.h"
#include "MotionValues.h"
#include "core/Assert.h"
#include "shaders/blank.frag.h"
#include "shaders/motion.frag.h"
#include "shaders/motion.vert.h"
#include "shaders/shape.frag.h"
#include "shaders/shape.vert.h"

namespace engine::bothEyes
{
    namespace
    {
        bool& getAllowed()
        {
            static bool isAllowed = false;
            return isAllowed;
        }

        // To draw what moved into, which there are a few of as the headset takes turns with them
        struct MotionTarget
        {
            unsigned int moves = 0;
            unsigned int depth = 0;
            unsigned int target = 0;
        };

        struct State
        {
            bool isNearnessKept = false;
            unsigned int blankShader = 0;
            unsigned int depth = 0; // Of what the eyes were last shown
            unsigned int motionShader = 0;
            std::vector<MotionTarget> targets;
        };

        State& getState()
        {
            static State state;
            return state;
        }

        void sendValues(unsigned int shader, const char* pName, const float* pValues, int size, int count)
        {
            const int place = renderer::findUniform(shader, pName);
            CORE_ASSERT(place >= 0);
            CORE_ASSERT(count > 0);
            renderer::setUniform(shader, place, pValues, (std::size_t)size * sizeof(float), count);
        }

        // 0 when it can't be drawn into
        unsigned int findTarget(const Motion& motion)
        {
            std::vector<MotionTarget>& targets = getState().targets;
            const auto it = std::find_if(targets.begin(), targets.end(), [&motion](const MotionTarget& known)
            {
                return known.moves == motion.moves && known.depth == motion.movesDepth;
            });
            if (it != targets.end())
            {
                return it->target;
            }
            const unsigned int target = renderer::wrapEyes(motion.moves, motion.movesDepth, 1);
            CORE_ASSERT(targets.size() < 100);
            CORE_ASSERT(target != 0);
            targets.push_back({ motion.moves, motion.movesDepth, target });
            return target;
        }

        // Over all of a target, with nothing left from what's drawn otherwise
        renderer::DrawState describeCovering(unsigned int shader)
        {
            renderer::DrawState state;
            CORE_ASSERT(shader != 0);
            state.shader = shader;
            state.cull = renderer::Cull::NONE;
            state.isBlending = false;
            return state;
        }
    }

    void allow()
    {
        CORE_ASSERT(!renderer::isOpen());
        getAllowed() = true;
    }

    bool isPossible()
    {
        return getAllowed() && CORE_ASSERT(IsWindowReady()) && renderer::canDrawBothEyes();
    }

    // Every shader was already converted with a version for this, which only has to be asked for
    std::string makeVertex(const char* pVertex)
    {
        CORE_ASSERT(pVertex != nullptr);
        return std::string(renderer::BOTH_EYES_MARK) + pVertex;
    }

    const char* getPlainVertex()
    {
        return shaders::SHAPE_VERT;
    }

    const char* getPlainFragment()
    {
        return shaders::SHAPE_FRAG;
    }

    unsigned int makeDepth(graphics::Part size)
    {
        CORE_ASSERT(isPossible());
        return renderer::makeEyeDepth(size.width, size.height);
    }

    void freeDepth(unsigned int depth)
    {
        renderer::freeTexture(depth); // Does nothing for 0
    }

    unsigned int wrapPictures(unsigned int texture, unsigned int depth, int samples)
    {
        CORE_ASSERT(texture != 0 && depth != 0);
        return renderer::wrapEyes(texture, depth, samples);
    }

    void placeEyes(const std::array<Matrix, 2>& moves)
    {
        CORE_ASSERT(isPossible());
        std::array<renderer::Matrix, 2> values{};
        for (std::size_t i = 0; i < values.size(); i++)
        {
            values[i] = std::to_array(MatrixToFloatV(moves[i]).v);
        }
        renderer::placeEyes(values);
    }

    // Depth never leaves the graphics chip as it is
    void endEyes() {}

    MotionKinds getMotionKinds()
    {
        return isPossible() && renderer::canKeepDepth() ? MotionKinds{ VK_FORMAT_R16G16B16A16_SFLOAT, VK_FORMAT_D32_SFLOAT } : MotionKinds{};
    }

    void keepNearness(bool isKept)
    {
        CORE_ASSERT(!isKept || getMotionKinds().moves != 0);
        getState().isNearnessKept = isKept;
    }

    void sayNearness()
    {
        if (!getState().isNearnessKept)
        {
            return;
        }
        rlDrawRenderBatchActive();
        State& known = getState();
        known.depth = renderer::keepDepth();
        known.blankShader = known.blankShader != 0 ? known.blankShader : renderer::makeShader(shaders::MOTION_VERT, shaders::BLANK_FRAG);
        if (known.depth == 0 || known.blankShader == 0)
        {
            return;
        }
        // Only what's drawn from now on has any opacity
        const renderer::DrawState before = renderer::getState();
        renderer::DrawState state = describeCovering(known.blankShader);
        state.isBlending = true;
        state.blend = { renderer::Factor::ZERO, renderer::Factor::ONE, renderer::Factor::ZERO, renderer::Factor::ZERO };
        state.writesDepth = false;
        state.viewport = before.viewport;
        renderer::getState() = state;
        renderer::drawCovering();
        renderer::getState() = before;
    }

    bool drawMotion(const Motion& motion)
    {
        if (!CORE_ASSERT(motion.eyes != 0 && motion.moves != 0 && motion.movesDepth != 0) || !CORE_ASSERT(motion.size.width > 0 && motion.size.height > 0))
        {
            return false;
        }
        rlDrawRenderBatchActive();
        State& known = getState();
        known.motionShader = known.motionShader != 0 ? known.motionShader : renderer::makeShader(shaders::MOTION_VERT, shaders::MOTION_FRAG);
        const unsigned int shader = known.motionShader;
        const unsigned int target = findTarget(motion);
        if (shader == 0 || target == 0 || known.depth == 0)
        {
            return false;
        }
        const std::array<int, 3> places = { 0, 1, 2 };
        renderer::setUniform(shader, renderer::findUniform(shader, "eyes"), &places[0], sizeof(int), 1);
        renderer::setUniform(shader, renderer::findUniform(shader, "panelPicture"), &places[1], sizeof(int), 1);
        renderer::setUniform(shader, renderer::findUniform(shader, "depths"), &places[2], sizeof(int), 1);
        sendMotion(motion, [shader](const char* pName, const float* pValues, int size, int count) { sendValues(shader, pName, pValues, size, count); });
        const renderer::DrawState before = renderer::getState();
        const unsigned int targetBefore = renderer::getTarget();
        renderer::letShadersRead(motion.eyes);
        renderer::useTarget(target);
        renderer::DrawState state = describeCovering(shader);
        state.testsDepth = true; // None is written without testing it
        state.isAlwaysInFront = true;
        state.viewport = { 0, 0, motion.size.width, motion.size.height };
        renderer::getState() = state;
        renderer::bindTexture(0, motion.eyes);
        renderer::bindTexture(1, motion.panelPicture);
        renderer::bindTexture(2, known.depth);
        renderer::drawCovering();
        renderer::bindTexture(0, 0);
        renderer::bindTexture(1, 0);
        renderer::bindTexture(2, 0);
        renderer::useTarget(targetBefore);
        renderer::getState() = before;
        return true;
    }
}
