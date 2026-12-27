#include "Thumbnails.h"

#include <algorithm>
#include <cmath>
#include <filesystem>
#include <utility>

#include <core/Assert.h>
#include <engine/FileChoices.h>
#include <engine/Tools.h>
#include <objects/Camera.h>

#include "EffectPreview.h"
#include "Files.h"
#include "SceneWindow.h"
#include "editor/Edits.h"
#include "editor/ProjectFiles.h"

namespace editor
{
    namespace fs = std::filesystem;

    namespace
    {
        constexpr std::string_view PICTURES = engine::PICTURE_ENDINGS;
        constexpr std::string_view MODELS = engine::MODEL_ENDINGS;
        constexpr const char* OBJECTS = ".prefab .scene"; // Which may need the game's code
        constexpr std::size_t MOST_KEPT = 400;
        constexpr int FRAMES_TO_REST = 600; // Before what draws them is put away
        constexpr float LENS = 28.0f; // Degrees
        constexpr float MOST_LENS = 100.0f;
        constexpr float SCENE_WIDER = 1.5f;

        // As large as fits, without changing its shape
        void shrink(engine::Image& image, int size)
        {
            if (image.isEmpty())
            {
                return;
            }
            const int longest = std::max(image.getWidth(), image.getHeight());
            CORE_ASSERT(longest > 0);
            if (longest > size)
            {
                image.resize(std::max(1, image.getWidth() * size / longest), std::max(1, image.getHeight() * size / longest));
            }
            CORE_ASSERT(std::max(image.getWidth(), image.getHeight()) <= size);
        }

        // Of the scene's own camera, or from beside and above all there is
        engine::Camera3D findCamera(const objects::World& world, bool isScene)
        {
            engine::Camera3D camera{};
            camera.up = { 0.0f, 1.0f, 0.0f };
            camera.fovy = LENS;
            camera.projection = engine::Projection::PERSPECTIVE;
            const objects::Camera* pCamera = isScene ? world.findComponent<objects::Camera>() : nullptr;
            if (pCamera != nullptr)
            {
                pCamera->aim(camera);
                camera.fovy = std::min(camera.fovy * SCENE_WIDER, MOST_LENS); // As a square would cut off its sides
                return camera;
            }
            const std::optional<Surround> around = findSurround(world.list());
            const Surround seen = around.value_or(Surround{ {}, 1.0f });
            const float away = seen.radius / std::sin(engine::toRadians(LENS) * 0.5f);
            camera.target = seen.middle;
            camera.position = seen.middle + normalize(engine::Vector3{ 0.62f, 0.45f, 0.78f }) * away;
            CORE_ASSERT(away > 0.0f);
            return camera;
        }
    }

    Thumbnails::~Thumbnails()
    {
        CORE_ASSERT(mpMaking == nullptr || mpMaking->pWorld == nullptr);
        unload();
    }

    void Thumbnails::setFolder(const std::string& folder)
    {
        if (folder == mFolder)
        {
            return;
        }
        stop();
        mAll.clear();
        mFolder = folder;
        CORE_ASSERT(mpMaking == nullptr);
    }

    std::int64_t Thumbnails::findStamp(const ProjectFiles& files, const std::string& path)
    {
        constexpr std::string_view START = "\"assets/";
        std::vector<std::string> needed = { path };
        std::int64_t stamp = 0;
        for (std::size_t i = 0; i < needed.size(); i++) // It grows as more are found, each of them once
        {
            const ProjectFiles::Entry* pEntry = files.find(needed[i]);
            if (pEntry != nullptr)
            {
                stamp = stamp != 0 ? std::max(stamp, pEntry->time) : pEntry->time;
            }
            const std::string text = pEntry != nullptr && (hasEnding(needed[i], OBJECTS) || engine::EffectDesign::isOne(needed[i])) ? readWhole(files.getFolder() + "/" + needed[i]) : std::string();
            std::size_t at = text.find(START);
            // Bounded: by how long the text is
            while (at != std::string::npos)
            {
                const std::size_t end = std::min(text.find('"', at + 1), text.size());
                const std::string named = text.substr(at + 1, end - at - 1);
                if (std::find(needed.begin(), needed.end(), named) == needed.end())
                {
                    needed.push_back(named);
                }
                at = text.find(START, end);
            }
        }
        CORE_ASSERT(!needed.empty());
        return stamp;
    }

    std::string Thumbnails::findKept(const std::string& path, std::int64_t stamp) const
    {
        std::string name = path;
        std::replace(name.begin(), name.end(), '/', '+');
        CORE_ASSERT(!mFolder.empty());
        return mFolder + "/" + name + "@" + std::to_string(stamp) + ".png";
    }

    std::string Thumbnails::findFile(const ProjectFiles& files, const std::string& path) const
    {
        CORE_ASSERT(!path.empty());
        const std::string kept = mFolder.empty() ? std::string() : findKept(path, findStamp(files, path));
        CORE_ASSERT(kept.empty() || kept.ends_with(".png"));
        return getFileTime(kept) != 0 ? kept : std::string();
    }

    const engine::Texture* Thumbnails::find(const ProjectFiles& files, const std::string& path)
    {
        CORE_ASSERT(!path.empty());
        if (!hasEnding(path, PICTURES) && !hasEnding(path, MODELS) && !hasEnding(path, OBJECTS) && !engine::EffectDesign::isOne(path))
        {
            return nullptr;
        }
        Kept& kept = mAll[path];
        kept.asked = mFrame;
        if (kept.version != files.getVersion())
        {
            const std::int64_t stamp = findStamp(files, path);
            std::error_code error;
            const bool isReady = !engine::FileChoices::needsPreparing(path) || std::filesystem::exists(engine::FileChoices::findReadable(path), error); // The copy beside the games
            kept.isMade = (kept.isMade && kept.stamp == stamp) || !isReady; // There's another stamp once it is
            kept.stamp = stamp;
            kept.version = files.getVersion();
        }
        CORE_ASSERT(kept.asked == mFrame);
        return kept.picture.isLoaded() ? &kept.picture : nullptr; // The one from before, until there's a new one
    }

    void Thumbnails::update(const ProjectFiles& files, bool hasCode)
    {
        if (!engine::isWindowOpen() || mFolder.empty()) // As in a test
        {
            return;
        }
        mLoader.update();
        if (mpMaking != nullptr && mpMaking->pWorld != nullptr)
        {
            drawOn();
        }
        else if (mpMaking != nullptr && mLoader.isDone())
        {
            finish();
        }
        else if (mpMaking == nullptr)
        {
            const auto isWanted = [this, hasCode](const std::pair<const std::string, Kept>& each) { return !each.second.isMade && each.second.asked == mFrame && (hasCode || !hasEnding(each.first, OBJECTS)); };
            const auto it = std::find_if(mAll.begin(), mAll.end(), isWanted);
            if (it != mAll.end())
            {
                start(files, it->first, it->second.stamp);
            }
            mRested++;
        }
        if (mRested > FRAMES_TO_REST)
        {
            mpRenderer.reset();
        }
        forgetSome();
        mFrame++;
        CORE_ASSERT(mFrame > 1);
    }

    void Thumbnails::start(const ProjectFiles& files, const std::string& path, std::int64_t stamp)
    {
        CORE_ASSERT(mpMaking == nullptr);
        CORE_ASSERT(mLoader.isDone());
        mLoader.clear();
        mpMaking = std::make_unique<Making>();
        mpMaking->path = path;
        mpMaking->stamp = stamp;
        const std::string kept = findKept(path, stamp);
        const std::string source = files.getFolder() + "/" + path;
        std::error_code error;
        const bool isKept = fs::exists(kept, error);
        if (isKept || hasEnding(path, PICTURES))
        {
            mpMaking->isRead = isKept;
            const auto read = [pMaking = mpMaking.get(), from = isKept ? kept : source]()
            {
                pMaking->image = engine::Image(from);
                shrink(pMaking->image, SIZE);
                return !pMaking->image.isEmpty();
            };
            const auto done = [this]()
            {
                save();
                return true;
            };
            mLoader.run(path, read, done);
            return;
        }
        mpMaking->pWorld = std::make_unique<objects::World>();
        const bool isEffect = engine::EffectDesign::isOne(path);
        if (isEffect ? !playEffect(source) : !fillWorld(path))
        {
            mpMaking->pWorld.reset();
            return;
        }
        mpMaking->camera = isEffect ? mpMaking->camera : findCamera(*mpMaking->pWorld, path.ends_with(".scene"));
        mpMaking->framesLeft = SceneRenderer::SMALL_FRAMES;
    }

    bool Thumbnails::fillWorld(const std::string& path)
    {
        objects::World& world = *mpMaking->pWorld;
        CORE_ASSERT(world.getCount() == 0);
        if (path.ends_with(".scene"))
        {
            return world.loadFile(path).isOk() && world.getCount() > 0;
        }
        Edits edits; // Which knows how files are put in a world
        edits.setWorld(&world);
        const bool isAdded = edits.addFile(path).isOk();
        edits.setWorld(nullptr);
        CORE_ASSERT(isAdded == (world.getCount() > 0));
        return isAdded;
    }

    bool Thumbnails::playEffect(const std::string& path)
    {
        constexpr float STEP = 1.0f / 60.0f;
        constexpr const char* NAME = "shown";
        const core::Result<engine::EffectDesign> read = engine::EffectDesign::load(path);
        CORE_ASSERT(mpMaking != nullptr);
        if (!read.isOk() || read.getValue().layers.empty())
        {
            return false;
        }
        const engine::EffectDesign design = makeSample(read.getValue());
        const bool isLasting = design.isForLasting();
        const EffectReach reach = measureEffect(design, !isLasting);
        mpMaking->pEffects = std::make_unique<engine::Effects>();
        engine::Effects& effects = *mpMaking->pEffects;
        effects.load();
        effects.addEffect(NAME, design);
        isLasting ? effects.start(NAME, {}) : effects.play(NAME, {});
        for (int i = 0; (float)i * STEP < reach.best; i++)
        {
            effects.update(STEP);
        }
        engine::Camera3D& camera = mpMaking->camera;
        camera.up = { 0.0f, 1.0f, 0.0f };
        camera.fovy = LENS;
        camera.projection = engine::Projection::PERSPECTIVE;
        camera.target = reach.middle;
        camera.position = reach.middle + normalize(engine::Vector3{ 0.3f, 0.2f, 0.9f }) * (reach.radius * 1.1f / std::sin(engine::toRadians(LENS) * 0.5f));
        CORE_ASSERT(reach.radius > 0.0f);
        return true;
    }

    void Thumbnails::drawOn()
    {
        constexpr int FINER = 2; // Times as large as it's kept, for smooth edges
        Making& making = *mpMaking;
        if (mpRenderer == nullptr)
        {
            mpRenderer = std::make_unique<SceneRenderer>();
        }
        mRested = 0;
        const bool isEffect = making.pEffects != nullptr;
        SceneRenderer::Shot shot = { .camera = making.camera, .width = SIZE * FINER, .height = SIZE * FINER, .isInStudio = !isEffect && !making.path.ends_with(".scene"), .isSmall = true };
        shot.background = isEffect ? engine::Color{ 27, 30, 36, 255 } : shot.background; // Most of them shine
        shot.pEffects = making.pEffects.get();
        const bool isDrawn = mpRenderer->draw(*making.pWorld, shot);
        making.framesLeft--;
        CORE_ASSERT(making.framesLeft >= 0);
        if (isDrawn && making.framesLeft > 0)
        {
            return;
        }
        making.image = isDrawn ? mpRenderer->getPicture().read() : engine::Image();
        making.pWorld->unload();
        making.pWorld.reset();
        making.pEffects.reset();
        const auto finer = [&making]()
        {
            shrink(making.image, SIZE);
            return !making.image.isEmpty();
        };
        const auto done = [this]()
        {
            save();
            return true;
        };
        mLoader.run(making.path, finer, done);
        CORE_ASSERT(!mLoader.isDone());
    }

    void Thumbnails::save()
    {
        CORE_ASSERT(mpMaking != nullptr);
        if (mpMaking->isRead || mpMaking->image.isEmpty())
        {
            return;
        }
        const std::string kept = findKept(mpMaking->path, mpMaking->stamp);
        const auto write = [pImage = &mpMaking->image, kept, folder = mFolder]()
        {
            std::error_code error;
            fs::create_directories(folder, error);
            const std::string start = kept.substr(0, kept.rfind('@') + 1);
            std::vector<fs::path> older;
            for (const std::string& name : findFiles(folder, ".png"))
            {
                const fs::path found = fs::path(folder) / name;
                if (found.generic_string().starts_with(start))
                {
                    older.push_back(found);
                }
            }
            for (const fs::path& path : older)
            {
                fs::remove(path, error);
            }
            return pImage->save(kept);
        };
        mLoader.run(kept, write);
        CORE_ASSERT(!mLoader.isDone());
    }

    void Thumbnails::finish()
    {
        CORE_ASSERT(mLoader.isDone());
        const std::unique_ptr<Making> pMade = std::exchange(mpMaking, nullptr);
        mLoader.clear();
        const auto it = mAll.find(pMade->path);
        if (it == mAll.end() || it->second.stamp != pMade->stamp) // It has changed again
        {
            return;
        }
        it->second.isMade = true;
        it->second.picture = pMade->image.isEmpty() ? engine::Texture() : engine::Texture(pMade->image);
        if (it->second.picture.isLoaded())
        {
            it->second.picture.setSmoothing(engine::Smoothing::MIPMAPS);
        }
        CORE_ASSERT(mpMaking == nullptr);
    }

    void Thumbnails::forgetSome()
    {
        if (mAll.size() > MOST_KEPT)
        {
            std::erase_if(mAll, [this](const std::pair<const std::string, Kept>& each) { return each.second.asked + 1 < mFrame; });
        }
        CORE_ASSERT(mFrame > 0);
    }

    void Thumbnails::stop()
    {
        mLoader.clear(); // Waits for what it's reading into
        if (mpMaking != nullptr && mpMaking->pWorld != nullptr)
        {
            mpMaking->pWorld->unload();
        }
        mpMaking.reset();
        CORE_ASSERT(mLoader.isDone());
    }

    void Thumbnails::unload()
    {
        stop();
        mAll.clear();
        mpRenderer.reset();
        CORE_ASSERT(mpMaking == nullptr);
    }
}
