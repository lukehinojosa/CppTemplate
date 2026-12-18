#include "creatures/Skin.h"

#include <algorithm>
#include <cmath>
#include <string>

#include <engine/Animator.h>
#include <engine/DrawSettings.h>
#include <engine/Lighting.h>

#include "DetailBones.h"
#include "SkinBuilder.h"
#include "SmoothSkin.h"
#include "core/Assert.h"

using engine::Color;
using engine::Matrix;
using engine::Vector3;

namespace creatures
{
    namespace
    {
        // Where a detail sits, as a box it just fits in
        Matrix placeDetail(const Detail& detail, bool isOtherSide)
        {
            const float side = isOtherSide ? -1.0f : 1.0f;
            const Vector3 turn = { engine::toRadians(detail.turn.x), engine::toRadians(detail.turn.y) * side, engine::toRadians(detail.turn.z) * side };
            CORE_ASSERT(std::isfinite(dot(detail.size, detail.size)));
            return engine::makeScale(detail.size) * engine::makeRotation(engine::fromEuler(turn.x, turn.y, turn.z)) *
                   engine::makeTranslation(isOtherSide ? mirror(detail.place) : detail.place);
        }

        struct LimbBones
        {
            const LimbDesign* pLimb = nullptr;
            std::size_t first = 0;
            std::size_t count = 0;
        };

        // In the order that Creature numbers them
        std::vector<LimbBones> countBones(const Design& design, const std::vector<LimbDesign>& limbs)
        {
            std::vector<LimbBones> found;
            std::size_t next = design.spine.size() - 1;
            CORE_ASSERT(design.spine.size() >= 2);
            found.reserve(limbs.size());
            for (const LimbDesign& limb : limbs)
            {
                found.push_back({ &limb, next, limb.countBones() });
                next += found.back().count;
            }
            CORE_ASSERT(found.size() == limbs.size());
            return found;
        }

        void addFoot(SkinBuilder& builder, const LimbBones& bones, Color color)
        {
            const LimbDesign& limb = *bones.pLimb;
            const Vector3 ankle = limb.joints.back();
            const float height = std::max(ankle.y * 1.7f, limb.radii.back() * 2.0f);
            CORE_ASSERT(limb.foot.x > 0.0f && limb.foot.y > 0.0f);
            CORE_ASSERT(bones.count >= 2);
            const Vector3 middle = { ankle.x, height * 0.28f, ankle.z + limb.foot.x * 0.22f };
            builder.addBall(engine::makeScale({ limb.foot.y, height * 1.2f, limb.foot.x * 1.08f }) * engine::makeTranslation(middle), bones.first + bones.count - 1, color, 0.0f);
        }

        void addTubes(SkinBuilder& builder, const Design& design, const std::vector<LimbBones>& bones);
        void addDetails(SkinBuilder& builder, const Design& design, bool isSmooth);

        Matrix findMove(const engine::BonePlace& now, Vector3 rest)
        {
            return engine::makeTranslation(-rest) * engine::makeRotation(now.turn) * engine::makeTranslation(now.position);
        }
    }

    std::vector<Skin::Part> Skin::build(const Design& design, float rounder, SkinShape shape)
    {
        SkinBuilder builder(rounder);
        if (!CORE_ASSERT(design.check().isOk()))
        {
            return {};
        }
        const std::vector<LimbDesign> limbs = design.getAllLimbs();
        const std::vector<LimbBones> bones = countBones(design, limbs);
        std::vector<Part> parts = shape == SkinShape::SMOOTH ? makeSmoothParts(design, rounder) : std::vector<Part>{};
        if (shape == SkinShape::TUBES)
        {
            addTubes(builder, design, bones);
        }
        addDetails(builder, design, shape == SkinShape::SMOOTH);
        for (Part& part : builder.takeParts())
        {
            if (!part.shape.positions.empty())
            {
                parts.push_back(std::move(part));
            }
        }
        CORE_ASSERT(!parts.empty());
        return parts;
    }

    namespace
    {
        void addTubes(SkinBuilder& builder, const Design& design, const std::vector<LimbBones>& bones)
        {
            SkinBuilder::Tube body;
            for (const SpinePoint& point : design.spine)
            {
                body.places.push_back(point.place);
                body.radii.push_back(point.radius);
                body.flatness.push_back(point.flatness);
            }
            body.color = design.color;
            body.under = design.belly;
            builder.addTube(body);
            CORE_ASSERT(!body.places.empty());
            for (const LimbBones& limb : bones)
            {
                const bool hasColor = limb.pLimb->color.a > 0;
                const Color color = hasColor ? limb.pLimb->color : design.color;
                builder.addTube({ limb.pLimb->joints, limb.pLimb->radii, {}, limb.first, color, hasColor || limb.pLimb->kind == LimbKind::LEG ? color : design.belly });
                if (limb.pLimb->kind == LimbKind::LEG && limb.pLimb->foot.x > 0.0f)
                {
                    addFoot(builder, limb, color);
                }
            }
            CORE_ASSERT(body.radii.size() == body.places.size());
        }

        void addDetails(SkinBuilder& builder, const Design& design, bool isSmooth)
        {
            CORE_ASSERT(design.spine.size() >= 2);
            for (const Detail& detail : design.details)
            {
                if (isSmooth && isMeltedIn(design, detail) && !isOnJaw(design, detail))
                {
                    continue; // Already part of the smooth skin
                }
                for (int side = 0; side < (detail.isMirrored ? 2 : 1); side++)
                {
                    const std::size_t bone = findDetailBone(design, detail, side == 1);
                    const Matrix place = placeDetail(detail, side == 1);
                    switch (detail.shape)
                    {
                        case DetailShape::BALL:
                            builder.addBall(place, bone, detail.color);
                            break;
                        case DetailShape::BOX:
                            builder.addBox(place, bone, detail.color);
                            break;
                        case DetailShape::CONE:
                            builder.addCone(place, bone, detail.color);
                            break;
                    }
                }
            }
            CORE_ASSERT(!design.spine.empty());
        }
    }

    Skin::Skin(const Design& design, SkinShape shape)
    {
        surface.roughness = 0.72f;
        for (Part& part : build(design, 1.0f, shape))
        {
            mFine.push_back({ engine::Mesh(part.shape), std::move(part.bones), part.isBothSides });
        }
        for (Part& part : build(design, 0.0f, shape))
        {
            mCoarse.push_back({ engine::Mesh(part.shape), std::move(part.bones), part.isBothSides });
        }
        CORE_ASSERT(!mFine.empty());
        CORE_ASSERT(!mCoarse.empty());
    }

    template<typename FindMove>
    void Skin::drawPieces(const std::vector<Piece>& pieces, const Matrix& transform, const engine::Lighting& lighting, FindMove findMove) const
    {
        for (const Piece& piece : pieces)
        {
            std::array<Matrix, engine::MOST_BONES> moves{};
            CORE_ASSERT(piece.bones.size() <= moves.size());
            std::transform(piece.bones.begin(), piece.bones.end(), moves.begin(), findMove);
            engine::Material material;
            material.pShader = &lighting.getAnimatedShader();
            material.surface = surface;
            if (piece.isBothSides)
            {
                engine::setBothSides(true);
            }
            engine::drawBentMesh(piece.mesh, std::span<const Matrix>(moves.data(), piece.bones.size()), transform, material);
            if (piece.isBothSides)
            {
                engine::setBothSides(false);
            }
        }
    }

    void Skin::draw(const Creature& creature, const engine::Lighting& lighting) const
    {
        const std::span<const engine::BonePlace> places = creature.getPlaces();
        const engine::Skeleton& skeleton = creature.getSkeleton();
        CORE_ASSERT(isLoaded());
        CORE_ASSERT((int)places.size() == skeleton.getBoneCount());
        const auto find = [places, &skeleton](std::size_t bone) { return findMove(places[bone], skeleton.getRestInModel((int)bone).position); };
        drawPieces(creature.getCare() == Care::FULL ? mFine : mCoarse, creature.getTransform(), lighting, find);
    }

    void Skin::draw(std::span<const engine::BonePlace> places, const engine::Skeleton& skeleton, const Matrix& transform, const engine::Lighting& lighting, Care care) const
    {
        CORE_ASSERT(isLoaded());
        CORE_ASSERT((int)places.size() == skeleton.getBoneCount());
        const auto find = [places, &skeleton](std::size_t bone) { return findMove(places[bone], skeleton.getRestInModel((int)bone).position); };
        drawPieces(care == Care::FULL ? mFine : mCoarse, transform, lighting, find);
    }

    void Skin::draw(const engine::Animator& animator, const Matrix& transform, const engine::Lighting& lighting, Care care) const
    {
        const std::span<const Matrix> moves = animator.getMoves();
        CORE_ASSERT(isLoaded());
        CORE_ASSERT(!moves.empty());
        drawPieces(care == Care::FULL ? mFine : mCoarse, transform, lighting, [moves](std::size_t bone) { return moves[bone]; });
    }
}
