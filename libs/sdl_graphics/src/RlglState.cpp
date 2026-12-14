#include "Rlgl.h"

#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <cstring>
#include <iterator>

#include <raymath.h>

#include <core/Assert.h>

#include "sdl_graphics/Raylib.h"
#include "shaders/shape.frag.h"
#include "shaders/shape.vert.h"

using namespace sdl_graphics;
using namespace sdl_graphics::rlgl;

namespace
{
    constexpr float MOST_COLOR = 255.0f;
    constexpr std::size_t BYTES_PER_PIXEL = 4;
    constexpr Color WHITE = { 1.0f, 1.0f, 1.0f, 1.0f };

    Factor toFactor(int factor)
    {
        switch (factor)
        {
        case RL_ZERO:
            return Factor::ZERO;
        case RL_SRC_COLOR:
            return Factor::SOURCE_COLOR;
        case RL_ONE_MINUS_SRC_COLOR:
            return Factor::ONE_MINUS_SOURCE_COLOR;
        case RL_SRC_ALPHA:
            return Factor::SOURCE_ALPHA;
        case RL_ONE_MINUS_SRC_ALPHA:
            return Factor::ONE_MINUS_SOURCE_ALPHA;
        case RL_DST_ALPHA:
            return Factor::TARGET_ALPHA;
        case RL_ONE_MINUS_DST_ALPHA:
            return Factor::ONE_MINUS_TARGET_ALPHA;
        case RL_DST_COLOR:
            return Factor::TARGET_COLOR;
        case RL_ONE_MINUS_DST_COLOR:
            return Factor::ONE_MINUS_TARGET_COLOR;
        case RL_SRC_ALPHA_SATURATE:
            return Factor::SOURCE_ALPHA_SATURATED;
        default:
            CORE_ASSERT(factor == RL_ONE); // Constant colours are left out, as nothing can set one
            return Factor::ONE;
        }
    }

    BlendOperation toOperation(int equation)
    {
        switch (equation)
        {
        case RL_FUNC_SUBTRACT:
            return BlendOperation::SUBTRACT;
        case RL_FUNC_REVERSE_SUBTRACT:
            return BlendOperation::REVERSE_SUBTRACT;
        case RL_MIN:
            return BlendOperation::LOWEST;
        case RL_MAX:
            return BlendOperation::HIGHEST;
        default:
            CORE_ASSERT(equation == RL_FUNC_ADD);
            return BlendOperation::ADD;
        }
    }

    Blend makeBlend(Factor source, Factor target, BlendOperation operation = BlendOperation::ADD)
    {
        return { source, target, source, target, operation, operation };
    }

    Blend findBlend(int mode)
    {
        switch (mode)
        {
        case RL_BLEND_ADDITIVE:
            return makeBlend(Factor::SOURCE_ALPHA, Factor::ONE);
        case RL_BLEND_MULTIPLIED:
            return makeBlend(Factor::TARGET_COLOR, Factor::ONE_MINUS_SOURCE_ALPHA);
        case RL_BLEND_ADD_COLORS:
            return makeBlend(Factor::ONE, Factor::ONE);
        case RL_BLEND_SUBTRACT_COLORS:
            return makeBlend(Factor::ONE, Factor::ONE, BlendOperation::SUBTRACT);
        case RL_BLEND_ALPHA_PREMULTIPLY:
            return makeBlend(Factor::ONE, Factor::ONE_MINUS_SOURCE_ALPHA);
        case RL_BLEND_CUSTOM:
        case RL_BLEND_CUSTOM_SEPARATE:
            return state().customBlend;
        default:
            CORE_ASSERT(mode == RL_BLEND_ALPHA);
            return makeBlend(Factor::SOURCE_ALPHA, Factor::ONE_MINUS_SOURCE_ALPHA);
        }
    }

    void loadDefaultShader()
    {
        State& now = state();
        now.shader = makeShader(shaders::SHAPE_VERT, shaders::SHAPE_FRAG);
        CORE_ASSERT(now.shader != 0);
        now.locations.fill(-1);
        now.locations[RL_SHADER_LOC_VERTEX_POSITION] = findInput(now.shader, RL_DEFAULT_SHADER_ATTRIB_NAME_POSITION);
        now.locations[RL_SHADER_LOC_VERTEX_TEXCOORD01] = findInput(now.shader, RL_DEFAULT_SHADER_ATTRIB_NAME_TEXCOORD);
        now.locations[RL_SHADER_LOC_VERTEX_COLOR] = findInput(now.shader, RL_DEFAULT_SHADER_ATTRIB_NAME_COLOR);
        now.locations[RL_SHADER_LOC_MATRIX_MVP] = findUniform(now.shader, RL_DEFAULT_SHADER_UNIFORM_NAME_MVP);
        now.locations[RL_SHADER_LOC_COLOR_DIFFUSE] = findUniform(now.shader, RL_DEFAULT_SHADER_UNIFORM_NAME_COLOR);
        now.locations[RL_SHADER_LOC_MAP_DIFFUSE] = findUniform(now.shader, RL_DEFAULT_SHADER_SAMPLER2D_NAME_TEXTURE0);
        CORE_ASSERT(now.locations[RL_SHADER_LOC_MATRIX_MVP] >= 0);
    }

    void prepareBatch()
    {
        constexpr std::array<std::uint32_t, INDICES_PER_QUAD> CORNERS = { 0, 1, 2, 0, 2, 3 };
        Batch& batch = state().batch;
        std::vector<std::uint32_t> indices;
        indices.reserve(MAX_BATCH_VERTICES / VERTICES_PER_QUAD * INDICES_PER_QUAD);
        for (std::uint32_t first = 0; first < MAX_BATCH_VERTICES; first += (std::uint32_t)VERTICES_PER_QUAD)
        {
            std::transform(CORNERS.begin(), CORNERS.end(), std::back_inserter(indices), [first](std::uint32_t corner) { return first + corner; });
        }
        batch.quadIndices = makeBuffer(BufferUse::INDICES, indices.data(), indices.size() * sizeof(std::uint32_t));
        CORE_ASSERT(batch.quadIndices != 0);
        CORE_ASSERT(state().whiteTexture != 0 && state().shader != 0);
        batch.vertices.reserve(MAX_BATCH_VERTICES);
        batch.draws.reserve(MAX_BATCH_DRAWS);
        batch.draws.push_back({ RL_QUADS, state().whiteTexture, 0 });
        batch.texture = state().whiteTexture;
        batch.shader = state().shader;
        batch.pLocations = state().locations.data();
    }

    Stream writeClearingShape()
    {
        constexpr std::array<std::array<float, 2>, INDICES_PER_QUAD> CORNERS = { { { -1, -1 }, { 1, -1 }, { 1, 1 }, { -1, -1 }, { 1, 1 }, { -1, 1 } } };
        const Color& color = state().clearColor;
        std::array<BatchVertex, CORNERS.size()> vertices{};
        for (std::size_t i = 0; i < CORNERS.size(); i++)
        {
            vertices[i].position = { CORNERS[i][0], CORNERS[i][1], 1.0f };
            std::transform(color.begin(), color.end(), vertices[i].color.begin(), [](float part) { return (unsigned char)std::lround(part * MOST_COLOR); });
        }
        const Stream stream = streamVertices(sizeof(vertices));
        if (CORE_ASSERT(stream.pData != nullptr))
        {
            std::memcpy(stream.pData, vertices.data(), sizeof(vertices));
        }
        return stream;
    }

    // The graphics card has no way to clear only part of a target, so that part is drawn over instead
    void clearPart()
    {
        const State& now = state();
        CORE_ASSERT(getState().hasScissor);
        const Stream stream = writeClearingShape();
        if (stream.pData == nullptr)
        {
            return;
        }
        const DrawState before = getState();
        DrawState& how = getState();
        how.shader = now.shader;
        how.isBlending = false;
        how.testsDepth = true;
        how.isAlwaysInFront = true;
        how.isWireframe = false;
        how.cull = Cull::NONE;
        how.viewport = how.scissor;
        const std::array<float, 16> inPlace = toFloats(MatrixIdentity());
        setUniform(now.shader, now.locations[RL_SHADER_LOC_MATRIX_MVP], inPlace.data(), sizeof(inPlace), 1);
        setUniform(now.shader, now.locations[RL_SHADER_LOC_COLOR_DIFFUSE], WHITE.data(), sizeof(WHITE), 1);
        bindTexture(0, now.whiteTexture);
        Draw what;
        what.count = INDICES_PER_QUAD;
        CORE_ASSERT(now.whiteTexture != 0);
        draw(describeBatch(stream), what);
        CORE_ASSERT(getState().hasScissor);
        getState() = before;
    }
}

namespace sdl_graphics::rlgl
{
    State& state()
    {
        static State instance;
        return instance;
    }
}

extern "C"
{
    bool SdlGraphicsOpen(SDL_Window* pWindow, int samples)
    {
        return open(pWindow, samples);
    }

    void SdlGraphicsPresent(void)
    {
        present();
    }

    void SdlGraphicsSetSwapInterval(int interval)
    {
        setScreenSync(interval != 0 ? ScreenSync::WAIT : ScreenSync::IGNORE);
    }

    void rlglInit(int width, int height)
    {
        constexpr std::array<unsigned char, BYTES_PER_PIXEL> PIXEL = { 255, 255, 255, 255 };
        State& now = state();
        if (!CORE_ASSERT(isOpen()) || !CORE_ASSERT(width > 0 && height > 0))
        {
            return;
        }
        now.whiteTexture = rlLoadTexture(PIXEL.data(), 1, 1, RL_PIXELFORMAT_UNCOMPRESSED_R8G8B8A8, 1);
        loadDefaultShader();
        prepareBatch();
        now.matrices.projection = MatrixIdentity();
        now.matrices.modelview = MatrixIdentity();
        now.matrices.transform = MatrixIdentity();
        now.width = width;
        now.height = height;
        getState().viewport = { 0, 0, width, height };
        rlClearScreenBuffers();
    }

    void rlglClose(void)
    {
        state() = {};
        close();
    }

    // The answer that has raylib open its window without OpenGL
    int rlGetVersion(void)
    {
        return RL_OPENGL_SOFTWARE;
    }

    void rlLoadExtensions(void*)
    {
        CORE_ASSERT(false); // These are OpenGL's
    }

    void rlSetFramebufferWidth(int width)
    {
        state().width = width;
    }

    int rlGetFramebufferWidth(void)
    {
        return state().width;
    }

    void rlSetFramebufferHeight(int height)
    {
        state().height = height;
    }

    int rlGetFramebufferHeight(void)
    {
        return state().height;
    }

    unsigned int rlGetTextureIdDefault(void)
    {
        return state().whiteTexture;
    }

    unsigned int rlGetShaderIdDefault(void)
    {
        return state().shader;
    }

    int* rlGetShaderLocsDefault(void)
    {
        return state().locations.data();
    }

    void rlViewport(int x, int y, int width, int height)
    {
        getState().viewport = { x, y, width, height };
    }

    void rlScissor(int x, int y, int width, int height)
    {
        getState().scissor = { x, y, width, height };
    }

    void rlEnableScissorTest(void)
    {
        getState().hasScissor = true;
    }

    void rlDisableScissorTest(void)
    {
        getState().hasScissor = false;
    }

    void rlEnableColorBlend(void)
    {
        getState().isBlending = true;
    }

    void rlDisableColorBlend(void)
    {
        getState().isBlending = false;
    }

    void rlEnableDepthTest(void)
    {
        getState().testsDepth = true;
    }

    void rlDisableDepthTest(void)
    {
        getState().testsDepth = false;
    }

    void rlEnableDepthMask(void)
    {
        getState().writesDepth = true;
    }

    void rlDisableDepthMask(void)
    {
        getState().writesDepth = false;
    }

    void rlEnableBackfaceCulling(void)
    {
        getState().cull = Cull::BACK;
    }

    void rlDisableBackfaceCulling(void)
    {
        getState().cull = Cull::NONE;
    }

    void rlEnableWireMode(void)
    {
        getState().isWireframe = true;
    }

    void rlDisableWireMode(void)
    {
        getState().isWireframe = false;
    }

    void rlClearColor(unsigned char r, unsigned char g, unsigned char b, unsigned char a)
    {
        state().clearColor = { (float)r / MOST_COLOR, (float)g / MOST_COLOR, (float)b / MOST_COLOR, (float)a / MOST_COLOR };
    }

    void rlClearScreenBuffers(void)
    {
        getState().hasScissor ? clearPart() : clear(state().clearColor);
    }

    void rlSetBlendMode(int mode)
    {
        State& now = state();
        const bool isCustom = mode == RL_BLEND_CUSTOM || mode == RL_BLEND_CUSTOM_SEPARATE;
        if (now.blendMode == mode && !(isCustom && now.isCustomBlendNew))
        {
            return;
        }
        drawBatch();
        getState().blend = findBlend(mode);
        now.blendMode = mode;
        now.isCustomBlendNew = false;
        CORE_ASSERT(now.batch.vertices.empty());
    }

    void rlSetBlendFactors(int glSrcFactor, int glDstFactor, int glEquation)
    {
        state().customBlend = makeBlend(toFactor(glSrcFactor), toFactor(glDstFactor), toOperation(glEquation));
        state().isCustomBlendNew = true;
    }

    void rlSetBlendFactorsSeparate(int glSrcRGB, int glDstRGB, int glSrcAlpha, int glDstAlpha, int glEqRGB, int glEqAlpha)
    {
        state().customBlend = { toFactor(glSrcRGB), toFactor(glDstRGB), toFactor(glSrcAlpha), toFactor(glDstAlpha), toOperation(glEqRGB), toOperation(glEqAlpha) };
        state().isCustomBlendNew = true;
    }

    void rlEnableFramebuffer(unsigned int id)
    {
        useTarget(id);
    }

    void rlDisableFramebuffer(void)
    {
        useTarget(WINDOW);
    }

    unsigned int rlGetActiveFramebuffer(void)
    {
        return getTarget();
    }

    unsigned int rlLoadFramebuffer(void)
    {
        return makeTarget();
    }

    void rlFramebufferAttach(unsigned int id, unsigned int texId, int attachType, int texType, int mipLevel)
    {
        // Drawing into one side of a cube, a smaller copy or several textures at once has no use here yet
        CORE_ASSERT(mipLevel == 0 && (texType == RL_ATTACHMENT_TEXTURE2D || texType == RL_ATTACHMENT_RENDERBUFFER));
        CORE_ASSERT(attachType == RL_ATTACHMENT_DEPTH || attachType == RL_ATTACHMENT_COLOR_CHANNEL0);
        attachType == RL_ATTACHMENT_DEPTH ? attachDepth(id, texId) : attachColor(id, texId);
        useTarget(WINDOW);
    }

    bool rlFramebufferComplete(unsigned int id)
    {
        return isComplete(id);
    }

    // Takes its depth texture along
    void rlUnloadFramebuffer(unsigned int id)
    {
        freeTexture(getDepth(id));
        freeTarget(id);
        useTarget(WINDOW);
    }

    unsigned char* rlReadScreenPixels(int width, int height)
    {
        CORE_ASSERT(width > 0 && height > 0);
        const std::size_t rows = (std::size_t)height;
        const std::size_t row = (std::size_t)width * BYTES_PER_PIXEL;
        // raylib frees this itself, with C's free()
        unsigned char* pPixels = (unsigned char*)std::calloc(rows, row);
        if (!CORE_ASSERT(pPixels != nullptr) || !readTarget(width, height, pPixels))
        {
            return pPixels;
        }
        for (std::size_t y = 0; y < rows / 2; y++)
        {
            std::swap_ranges(pPixels + y * row, pPixels + (y + 1) * row, pPixels + (rows - 1 - y) * row);
        }
        for (std::size_t i = BYTES_PER_PIXEL - 1; i < row * rows; i += BYTES_PER_PIXEL)
        {
            pPixels[i] = 255;
        }
        return pPixels;
    }
}
