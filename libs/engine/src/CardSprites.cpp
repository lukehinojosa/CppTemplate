#include "CardSprites.h"

#include "shaders/crowd_arrange.comp.h"
#include "shaders/crowd_move.comp.h"
#include "shaders/crowd_show.comp.h"
#include "shaders/points_arrange.comp.h"
#include "shaders/points_show.comp.h"
#include "shaders/sort_far.comp.h"
#include "shaders/sort_near.comp.h"
#include "shaders/sprites.frag.h"
#include "shaders/sprites.vert.h"

#include <algorithm>
#include <bit>
#include <cstdint>
#include <span>

#include <raylib.h>
#include <rlgl.h>

#include "RaylibResources.h"
#include "core/Assert.h"
#include "engine/Graphics.h"

namespace engine
{
    namespace
    {
        constexpr int CORNERS = 6; // Of the two triangles of each
        constexpr std::size_t NEAR_SIZE = 256; // How many sort_near does at a time
        constexpr std::size_t FLOATS = 12; // In one of them
        using Counts = std::array<std::uint32_t, 4>;
    }

    bool CardTools::areLoaded() const
    {
        const std::array<const ComputeShader*, 7> all = { &sortNear, &sortFar, &moveCrowd, &arrangeCrowd, &showCrowd, &arrangePoints, &showPoints };
        return draw.isLoaded() && std::all_of(all.begin(), all.end(), [](const ComputeShader* pShader) { return pShader->isLoaded(); });
    }

    std::shared_ptr<CardTools> CardTools::share()
    {
        static std::weak_ptr<CardTools> shared;
        std::shared_ptr<CardTools> pTools = shared.lock();
        if (pTools != nullptr || !ComputeShader::isPossible())
        {
            return pTools;
        }
        CORE_ASSERT(IsWindowReady());
        pTools = std::make_shared<CardTools>();
        pTools->sortNear = ComputeShader(shaders::SORT_NEAR_COMP);
        pTools->sortFar = ComputeShader(shaders::SORT_FAR_COMP);
        pTools->moveCrowd = ComputeShader(shaders::CROWD_MOVE_COMP);
        pTools->arrangeCrowd = ComputeShader(shaders::CROWD_ARRANGE_COMP);
        pTools->showCrowd = ComputeShader(shaders::CROWD_SHOW_COMP);
        pTools->arrangePoints = ComputeShader(shaders::POINTS_ARRANGE_COMP);
        pTools->showPoints = ComputeShader(shaders::POINTS_SHOW_COMP);
        pTools->draw = Shader(shaders::SPRITES_VERT, shaders::SPRITES_FRAG);
        CORE_ASSERT(pTools->areLoaded());
        shared = pTools;
        return pTools;
    }

    void CardSprites::unload()
    {
        if (mArray != 0 && IsWindowReady())
        {
            rlUnloadVertexArray(mArray);
        }
        mArray = 0;
        CORE_ASSERT(mArray == 0);
    }

    bool CardSprites::fit(std::size_t most)
    {
        const std::size_t room = std::bit_ceil(std::max(most, FEWEST));
        if (room <= getRoom() && mArray != 0)
        {
            return true;
        }
        unload();
        mKeys = ComputeBuffer(room, 2 * sizeof(std::uint32_t));
        mCounts = ComputeBuffer(std::tuple_size_v<Counts>, sizeof(std::uint32_t));
        mSprites = ComputeBuffer(room, FLOATS * sizeof(float));
        if (!mKeys.isLoaded() || !mCounts.isLoaded() || !mSprites.isLoaded())
        {
            return false;
        }
        connect();
        CORE_ASSERT(getRoom() >= most);
        return mArray != 0;
    }

    void CardSprites::connect()
    {
        constexpr int SIZE = (int)(FLOATS * sizeof(float));
        CORE_ASSERT(mArray == 0);
        mArray = rlLoadVertexArray();
        rlEnableVertexArray(mArray);
        rlEnableVertexBuffer(mSprites.getId());
        rlSetVertexAttribute(0, 4, RL_FLOAT, false, SIZE, 0);
        rlSetVertexAttribute(1, 4, RL_FLOAT, false, SIZE, 8 * (int)sizeof(float));
        rlSetVertexAttribute(2, 3, RL_FLOAT, false, SIZE, 4 * (int)sizeof(float));
        rlSetVertexAttribute(3, 4, RL_UNSIGNED_BYTE, true, SIZE, 7 * (int)sizeof(float));
        for (unsigned int input = 0; input < 4; input++)
        {
            rlEnableVertexAttribute(input);
            rlSetVertexAttributeDivisor(input, 1);
        }
        rlDisableVertexBuffer();
        rlDisableVertexArray();
        CORE_ASSERT(mArray != 0);
    }

    void CardSprites::beginFinding(ComputeShader& shader)
    {
        constexpr Counts NONE = { CORNERS, 0, 0, 0 };
        CORE_ASSERT(mArray != 0);
        mCounts.set(std::span<const std::uint32_t>(NONE));
        shader.set("keys", mKeys);
        shader.set("counts", mCounts);
    }

    void CardSprites::sort(CardTools& tools)
    {
        const std::size_t room = getRoom();
        const int pairs = (int)(room / 2);
        CORE_ASSERT(std::has_single_bit(room));
        CORE_ASSERT(room >= NEAR_SIZE);
        tools.sortNear.set("keys", mKeys);
        tools.sortFar.set("keys", mKeys);
        tools.sortNear.set("isFirst", 1);
        tools.sortNear.run(pairs);
        tools.sortNear.set("isFirst", 0);
        // Larger and larger parts that are in order, each made from two that were
        for (std::size_t whole = NEAR_SIZE * 2; whole <= room; whole *= 2)
        {
            for (std::size_t span = whole; span > NEAR_SIZE; span /= 2)
            {
                tools.sortFar.set("span", (int)span);
                tools.sortFar.set("isTurned", span == whole ? 1 : 0);
                tools.sortFar.run(pairs);
            }
            tools.sortNear.run(pairs);
        }
    }

    void CardSprites::beginShowing(ComputeShader& shader)
    {
        CORE_ASSERT(mArray != 0);
        shader.set("keys", mKeys);
        shader.set("counts", mCounts);
        shader.set("sprites", mSprites);
    }

    void CardSprites::draw(CardTools& tools, const View& view, const TextureHandle& texture) const
    {
        if (!CORE_ASSERT(mArray != 0) || !CORE_ASSERT(texture.id != 0))
        {
            return;
        }
        const Vector3 back = getEyeAxes(view).back;
        const bool isAllOneWay = isFlat(view);
        tools.draw.set("eye", isAllOneWay ? Vector4{ back.x, back.y, back.z, 0.0f } : Vector4{ view.head.x, view.head.y, view.head.z, 1.0f });
        rlDrawRenderBatchActive();
        const ::Shader shader = toRaylib(&tools.draw);
        rlEnableShader(shader.id);
        rlSetUniformMatrix(shader.locs[SHADER_LOC_MATRIX_MVP], rlGetMatrixTransform() * rlGetMatrixModelview() * rlGetMatrixProjection());
        rlActiveTextureSlot(0);
        rlEnableTexture(texture.id);
        graphics::drawCounted(mArray, mCounts.getId(), 0);
        rlDisableTexture();
        rlDisableVertexArray();
        rlDisableShader();
        CORE_ASSERT(shader.id != 0);
    }

    EyeAxes getEyeAxes(const View& view)
    {
        const Matrix& m = view.view;
        CORE_ASSERT(m.m15 != 0.0f);
        return { { m.m0, m.m4, m.m8 }, { m.m2, m.m6, m.m10 } };
    }
}
