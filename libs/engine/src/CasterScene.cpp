#include "CasterScene.h"

#include <algorithm>
#include <bit>
#include <cmath>
#include <cstddef>
#include <utility>

#include <raymath.h>
#include <rlgl.h>

#include "RaylibResources.h"
#include "SurfaceValues.h"
#include "core/Assert.h"
#include "engine/Lighting.h"
#include "engine/Terrain.h"

namespace engine
{
    namespace
    {
        constexpr std::uint64_t HASH_START = 14695981039346656037u;
        constexpr std::uint64_t HASH_STEP = 1099511628211u;
        constexpr int BONES_PER_CORNER = 4;
        constexpr float MOST_SWAY = 0.6f; // Texels the wind may move things before a page is drawn again
        constexpr float NEAR_SWAY = 20.0f; // Metres
        constexpr int STILL_AFTER = 8; // Frames without moving
        constexpr int OLDEST = 1000; // Nothing counts any further

        std::uint64_t mix(std::uint64_t hash, std::span<const Matrix> places)
        {
            for (const Matrix& place : places)
            {
                for (const std::uint64_t part : std::bit_cast<std::array<std::uint64_t, 8>>(place))
                {
                    hash = (hash ^ part) * HASH_STEP;
                    hash ^= hash >> 32u;
                }
            }
            CORE_ASSERT(hash != 0 || places.empty());
            return hash;
        }

        void include(Box& box, Vector3 place)
        {
            CORE_ASSERT(std::isfinite(place.x + place.y + place.z));
            box.lowest = { std::min(box.lowest.x, place.x), std::min(box.lowest.y, place.y), std::min(box.lowest.z, place.z) };
            box.highest = { std::max(box.highest.x, place.x), std::max(box.highest.y, place.y), std::max(box.highest.z, place.z) };
        }

        Box makeEmpty()
        {
            constexpr float FAR = 1e30f;
            return { { FAR, FAR, FAR }, { -FAR, -FAR, -FAR } };
        }

        bool isEmpty(const Box& box)
        {
            return box.lowest.x > box.highest.x;
        }

        bool isSameBox(const Box& a, const Box& b)
        {
            return distance(a.lowest, b.lowest) == 0.0f && distance(a.highest, b.highest) == 0.0f;
        }

        // The box around a box once it's been moved
        Box place(const Box& box, const Matrix& by)
        {
            CORE_ASSERT(!isEmpty(box));
            const Vector3 middle = transform((box.lowest + box.highest) * 0.5f, by);
            const Vector3 half = (box.highest - box.lowest) * 0.5f;
            const Vector3 reach = { std::abs(by.m0) * half.x + std::abs(by.m4) * half.y + std::abs(by.m8) * half.z,
                                    std::abs(by.m1) * half.x + std::abs(by.m5) * half.y + std::abs(by.m9) * half.z,
                                    std::abs(by.m2) * half.x + std::abs(by.m6) * half.y + std::abs(by.m10) * half.z };
            CORE_ASSERT(reach.x >= 0.0f);
            return { middle - reach, middle + reach };
        }

        bool isIdentity(const Matrix& place)
        {
            const Matrix none = makeIdentity();
            return std::bit_cast<std::array<std::uint32_t, 16>>(place) == std::bit_cast<std::array<std::uint32_t, 16>>(none);
        }
    }

    void CasterScene::begin()
    {
        start();
        mCasters.clear();
        mMoves.clear();
        std::swap(mNow, mBefore);
        mNow.clear();
        CORE_ASSERT(mCasters.empty());
    }

    void CasterScene::end()
    {
        CORE_ASSERT(mNow.size() >= mCasters.size() || mCasters.empty());
        stop();
    }

    void CasterScene::unload()
    {
        CORE_ASSERT(getCurrent() != this);
        mCasters.clear();
        mMoves.clear();
        mNow.clear();
        mBefore.clear();
        mShapes.clear();
        mSwaying.clear();
    }

    const CasterScene::Shape& CasterScene::findShape(const ::Mesh& mesh)
    {
        CORE_ASSERT(mesh.vaoId != 0);
        Shape& shape = mShapes[mesh.vaoId];
        if (shape.vertices == mesh.vertexCount)
        {
            return shape;
        }
        shape = { mesh.vertexCount, makeEmpty(), {} };
        const bool bends = mesh.boneIndices != nullptr && mesh.boneWeights != nullptr;
        shape.held.assign(bends ? MOST_BONES : 0, makeEmpty());
        CORE_ASSERT(mesh.vertices != nullptr);
        for (int i = 0; i < mesh.vertexCount; i++)
        {
            const Vector3 corner = { mesh.vertices[i * 3], mesh.vertices[i * 3 + 1], mesh.vertices[i * 3 + 2] };
            include(shape.box, corner);
            for (int bone = i * BONES_PER_CORNER; bends && bone < (i + 1) * BONES_PER_CORNER; bone++)
            {
                if (mesh.boneWeights[bone] > 0.0f && CORE_ASSERT(mesh.boneIndices[bone] < shape.held.size()))
                {
                    include(shape.held[mesh.boneIndices[bone]], corner);
                }
            }
        }
        return shape;
    }

    // A corner ends up somewhere between where each of its bones would take it, so inside a box around all of those
    Box CasterScene::findBentBox(const ::Mesh& mesh, std::span<const Matrix> moves, const Matrix& where)
    {
        const Shape& shape = findShape(mesh);
        Box bent = makeEmpty();
        CORE_ASSERT(!shape.held.empty());
        for (std::size_t i = 0; i < std::min(moves.size(), shape.held.size()); i++)
        {
            if (!isEmpty(shape.held[i]))
            {
                const Box held = place(shape.held[i], moves[i]);
                include(bent, held.lowest);
                include(bent, held.highest);
            }
        }
        CORE_ASSERT(moves.size() <= MOST_BONES);
        return place(isEmpty(bent) ? shape.box : bent, where);
    }

    void CasterScene::note(const Caster& caster, std::span<const Matrix> moves)
    {
        CORE_ASSERT(getCurrent() == this);
        CORE_ASSERT(!isEmpty(caster.box));
        std::uint64_t hash = (HASH_START ^ caster.mesh.vaoId) * HASH_STEP;
        hash = (hash ^ caster.picture.id ^ ((std::uint64_t)std::bit_cast<std::uint32_t>(caster.cutout) << 32u)) * HASH_STEP;
        mNow.push_back({ mix(mix(hash, std::span(&caster.place, 1)), moves), caster.box, mCasters.size() });
        mCasters.push_back(caster);
    }

    void CasterScene::add(const ::Mesh& mesh, const Matrix& place, Color color, const TextureHandle& picture, const Surface& surface)
    {
        Caster caster{ Kind::MESH, mesh, place * rlGetMatrixTransform(), color, picture, surface.cutout };
        caster.box = engine::place(findShape(mesh).box, caster.place);
        CORE_ASSERT(mesh.vertexCount > 0);
        CORE_ASSERT(surface.cutout >= 0.0f);
        note(caster, {});
    }

    void CasterScene::addBent(const ::Mesh& mesh, std::span<const Matrix> moves, const Matrix& place, Color color, const TextureHandle& picture,
                              const Surface& surface)
    {
        Caster caster{ Kind::BENT, mesh, place * rlGetMatrixTransform(), color, picture, surface.cutout, mMoves.size(), moves.size() };
        caster.box = findBentBox(mesh, moves, caster.place);
        mMoves.insert(mMoves.end(), moves.begin(), moves.end());
        CORE_ASSERT(moves.size() <= MOST_BONES);
        CORE_ASSERT(mesh.vertexCount > 0);
        note(caster, moves);
    }

    void CasterScene::addCopies(const GatheredCopies& copies)
    {
        CORE_ASSERT(copies.mesh.isLoaded());
        Caster caster{ Kind::COPIES, copies.mesh.getData()->mesh, rlGetMatrixTransform() };
        caster.pCopies = &copies.drawn;
        const Box all = copies.drawn.getBox();
        caster.box = place(all, caster.place);
        CORE_ASSERT(copies.drawn.getCount() > 0);
        note(caster, {});
    }

    void CasterScene::addGround(Terrain& terrain, const ::Mesh& mesh, const Lighting& lighting, Color color)
    {
        CORE_ASSERT(mesh.vertexCount > 0);
        CORE_ASSERT(lighting.isCasting());
        Caster caster{ Kind::GROUND, mesh, rlGetMatrixTransform(), color };
        caster.pGround = &terrain;
        caster.box = place(findShape(mesh).box, caster.place);
        note(caster, {});
    }

    void CasterScene::follow(const Caster& caster, Swaying& swaying, ShadowPages& pages) const
    {
        CORE_ASSERT(caster.pCopies != nullptr);
        CORE_ASSERT(caster.pCopies->getVersion() != 0);
        if (swaying.version == caster.pCopies->getVersion())
        {
            return;
        }
        const std::size_t count = caster.pCopies->countParts();
        std::vector<Box> boxes;
        boxes.reserve(count);
        for (std::size_t i = 0; i < count; i++)
        {
            boxes.push_back(place(caster.pCopies->getPartBox(i), caster.place));
            const bool isSame = i < swaying.boxes.size() && isSameBox(boxes[i], swaying.boxes[i]);
            if (!isSame)
            {
                pages.invalidateAll(boxes[i], ShadowPages::Change::MOVED);
            }
            if (!isSame && i < swaying.boxes.size())
            {
                pages.invalidateAll(swaying.boxes[i], ShadowPages::Change::MOVED);
            }
        }
        for (std::size_t i = count; i < swaying.boxes.size(); i++)
        {
            pages.invalidateAll(swaying.boxes[i], ShadowPages::Change::MOVED);
        }
        swaying.boxes = std::move(boxes);
        swaying.version = caster.pCopies->getVersion();
        swaying.age = 0;
    }

    void CasterScene::blowForLamps(std::span<Vector3> before, const InstancedMesh::Sway& now, const Box& box, std::span<const ShadowLamp> lamps, ShadowPages& pages)
    {
        CORE_ASSERT(before.size() == (std::size_t)ShadowLamp::MIPS);
        float finest = 1e30f;
        for (const ShadowLamp& lamp : lamps)
        {
            CORE_ASSERT(lamp.faces > 0);
            if (lamp.isInRange(box))
            {
                finest = std::min(finest, lamp.getTexel(0, std::max(distance(now.tip, lamp.place), lamp.nearest)));
            }
        }
        for (int mip = 0; mip < ShadowLamp::MIPS; mip++)
        {
            Vector3& tip = before[(std::size_t)mip];
            if (distance(now.tip, tip) > MOST_SWAY * finest * (float)(1u << (unsigned int)mip))
            {
                tip = now.tip;
                pages.invalidateLamps(box, ShadowPages::Change::SWAYED, mip, mip);
            }
        }
    }

    void CasterScene::blow(const Caster& caster, Swaying& swaying, ShadowPages& pages, Vector3 eye)
    {
        CORE_ASSERT(caster.pCopies != nullptr);
        const std::size_t count = caster.pCopies->countParts();
        if (swaying.tips.size() != count)
        {
            swaying.tips.assign(count, {});
        }
        mNearLamps.clear();
        for (int i = 0; i < ShadowLamp::MOST; i++)
        {
            if (pages.getLamp(i).faces > 0 && pages.getLamp(i).isInRange(caster.box))
            {
                mNearLamps.push_back(pages.getLamp(i));
            }
        }
        rlPushMatrix();
        rlMultMatrixf(MatrixToFloatV(caster.place).v);
        CORE_ASSERT(count > 0);
        for (std::size_t i = 0; i < count; i++)
        {
            // Those further off show less of how they move
            const float away = distance(transform(caster.pCopies->getPlace(i), caster.place), eye);
            const std::size_t turns = away < NEAR_SWAY ? 1 : away < NEAR_SWAY * 4.0f ? 4 : 16;
            if ((i + mFrame) % turns != 0)
            {
                continue;
            }
            const InstancedMesh::Sway now = caster.pCopies->findSway(i);
            const Box box = place(now.box, caster.place);
            for (int level = 0; level <= pages.getLast(); level++)
            {
                Vector3& before = swaying.tips[i][(std::size_t)level];
                if (distance(now.tip, before) > MOST_SWAY * ShadowPages::getTexel(level))
                {
                    before = now.tip;
                    pages.invalidate(box, ShadowPages::Change::SWAYED, level, level);
                }
            }
            if (!mNearLamps.empty())
            {
                blowForLamps(std::span(swaying.tips[i]).subspan(ShadowPages::LEVELS), now, box, mNearLamps, pages);
            }
        }
        rlPopMatrix();
    }

    void CasterScene::findMoved(ShadowPages& pages)
    {
        const auto comesFirst = [](const Seen& a, const Seen& b) { return a.hash < b.hash; };
        std::sort(mNow.begin(), mNow.end(), comesFirst);
        CORE_ASSERT(std::is_sorted(mBefore.begin(), mBefore.end(), comesFirst));
        const auto leave = [&pages](const Seen& gone)
        {
            pages.invalidateAll(gone.box, ShadowPages::Change::MOVED);
            if (gone.isStill)
            {
                pages.invalidateAll(gone.box, ShadowPages::Change::SETTLED);
            }
        };
        auto before = mBefore.begin();
        for (Seen& now : mNow)
        {
            for (; before != mBefore.end() && before->hash < now.hash; ++before)
            {
                leave(*before);
            }
            if (before != mBefore.end() && before->hash == now.hash)
            {
                now.age = std::min(before->age + 1, OLDEST);
                now.wasStill = before->isStill;
                ++before;
            }
            else
            {
                pages.invalidateAll(now.box, ShadowPages::Change::MOVED);
            }
            CORE_ASSERT(now.caster < mCasters.size());
            mCasters[now.caster].isStill = now.age >= STILL_AFTER;
        }
        std::for_each(before, mBefore.end(), leave);
    }

    void CasterScene::findSettled(ShadowPages& pages)
    {
        CORE_ASSERT(mNow.size() == mCasters.size());
        for (Seen& now : mNow)
        {
            CORE_ASSERT(now.caster < mCasters.size());
            now.isStill = mCasters[now.caster].isStill;
            if (now.isStill != now.wasStill)
            {
                pages.invalidateAll(now.box, ShadowPages::Change::SETTLED);
            }
        }
    }

    void CasterScene::invalidate(ShadowPages& pages, Vector3 eye)
    {
        mFrame++;
        CORE_ASSERT(getCurrent() == nullptr);
        CORE_ASSERT(pages.getRoom() > 0);
        findMoved(pages);
        std::for_each(mSwaying.begin(), mSwaying.end(), [](SwayingOf& each) { each.second.isUsed = false; });
        for (Caster& caster : mCasters)
        {
            if (caster.kind != Kind::COPIES)
            {
                continue;
            }
            Swaying& swaying = mSwaying[caster.pCopies];
            swaying.isUsed = true;
            follow(caster, swaying, pages);
            swaying.age = std::min(swaying.age + 1, OLDEST);
            caster.isStill = caster.isStill && swaying.age > STILL_AFTER && !caster.pCopies->isSwaying();
            if (caster.pCopies->isSwaying())
            {
                blow(caster, swaying, pages, eye);
            }
        }
        findSettled(pages);
        std::erase_if(mSwaying, [](const SwayingOf& each) { return !each.second.isUsed; });
    }

    void CasterScene::lookAlong(const ShadowPages::Level& level, float texel)
    {
        CORE_ASSERT(level.isAimed);
        CORE_ASSERT(texel > 0.0f);
        mShadows.clear();
        for (const Caster& caster : mCasters)
        {
            const Vector3 middle = (caster.box.lowest + caster.box.highest) * 0.5f - level.anchor;
            const Vector3 half = (caster.box.highest - caster.box.lowest) * 0.5f;
            const auto reach = [half](Vector3 way) { return std::abs(way.x) * half.x + std::abs(way.y) * half.y + std::abs(way.z) * half.z; };
            Shadow shadow{ { dot(middle, level.right), dot(middle, level.up) }, { reach(level.right), reach(level.up) } };
            if (std::max(shadow.half.x, shadow.half.y) < texel * 0.25f)
            {
                shadow.half = { -1e30f, -1e30f }; // Too small to show
            }
            mShadows.push_back(shadow);
        }
    }

    void CasterScene::lookFrom(const ShadowLamp& lamp, int face, float least)
    {
        CORE_ASSERT(face >= 0 && face < lamp.faces);
        CORE_ASSERT(least >= 0.0f);
        mShadows.clear();
        for (const Caster& caster : mCasters)
        {
            const ShadowLamp::Part part = lamp.findPart(face, caster.box);
            const Vector2 half = (part.highest - part.lowest) * 0.5f;
            const bool isShown = part.isAny && std::max(half.x, half.y) >= least;
            mShadows.push_back({ (part.lowest + part.highest) * 0.5f, isShown ? half : Vector2{ -1e30f, -1e30f } });
        }
    }

    void CasterScene::drawMesh(const Shader& shader, const Caster& caster) const
    {
        Surface surface;
        surface.cutout = caster.cutout;
        const Shader* pShader = pickShader(&shader, surface);
        sendSurface(pShader, surface);
        MaterialMaps maps{};
        maps[0].texture = caster.picture;
        maps[0].texture.id = caster.picture.id != 0 ? caster.picture.id : rlGetTextureIdDefault();
        maps[0].color = caster.color;
        ::Material material{};
        material.shader = toRaylib(pShader);
        material.maps = maps.data();
        CORE_ASSERT(caster.mesh.vaoId != 0);
        DrawMesh(caster.mesh, material, caster.place);
    }

    void CasterScene::drawOne(const Lighting& lighting, const Caster& caster) const
    {
        CORE_ASSERT(getCurrent() == nullptr);
        CORE_ASSERT(caster.firstMove + caster.moves <= mMoves.size());
        const bool isMoved = caster.kind >= Kind::COPIES && !isIdentity(caster.place);
        if (isMoved)
        {
            rlPushMatrix();
            rlMultMatrixf(MatrixToFloatV(caster.place).v);
        }
        switch (caster.kind)
        {
        case Kind::MESH:
            drawMesh(lighting.getShader(), caster);
            break;
        case Kind::BENT:
            sendBones(lighting.getAnimatedShader(), std::span(mMoves).subspan(caster.firstMove, caster.moves));
            drawMesh(lighting.getAnimatedShader(), caster);
            break;
        case Kind::COPIES:
            caster.pCopies->draw();
            break;
        case Kind::GROUND:
            caster.pGround->draw(lighting, caster.color);
            break;
        }
        if (isMoved)
        {
            rlPopMatrix();
        }
    }

    void CasterScene::draw(const Lighting& lighting, Vector2 middle, float half, Part part) const
    {
        CORE_ASSERT(mShadows.size() == mCasters.size());
        CORE_ASSERT(half > 0.0f);
        for (std::size_t i = 0; i < mCasters.size(); i++)
        {
            const Shadow& shadow = mShadows[i];
            const bool isAsked = part == Part::ALL || (part == Part::STILL) == mCasters[i].isStill;
            if (isAsked && std::abs(shadow.middle.x - middle.x) < shadow.half.x + half && std::abs(shadow.middle.y - middle.y) < shadow.half.y + half)
            {
                drawOne(lighting, mCasters[i]);
            }
        }
    }

    void CasterScene::draw(const Lighting& lighting, const Frustum& seen) const
    {
        CORE_ASSERT(getCurrent() == nullptr);
        for (const Caster& caster : mCasters)
        {
            const Vector3 middle = (caster.box.lowest + caster.box.highest) * 0.5f;
            if (seen.canSee(middle, distance(middle, caster.box.highest)))
            {
                drawOne(lighting, caster);
            }
        }
        CORE_ASSERT(mCasters.size() <= mNow.size());
    }
}
