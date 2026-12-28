#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdint>
#include <filesystem>
#include <utility>

#include <core/Assert.h>
#include <engine/Tools.h>

#include "AroundShots.h"
#include "Pictures.h"
#include "SceneWindow.h"
#include "SurfaceParts.h"
#include "editor/Editor.h"

// Pictures of the game, of the editor and of its windows, saved to files
namespace editor
{
    namespace
    {
        using Outcome = core::Result<core::Data>;

        constexpr int FRAMES_TO_SETTLE = 4; // For a window that has just been opened to have its size
        constexpr int MOST_FRAMES = 60; // Before giving up on one
        constexpr int MOST_NAMES = 100000;
        constexpr int MOST_ACROSS = 8192; // Pixels
    }

    void Editor::addCaptureCommands()
    {
        const std::vector<Argument> usual = { { "path", "the .png file to write, or a new one in .editor/captures unless given", false, Argument::Kind::PATH },
                                              { "largest", "the most pixels it can be across or down, or as it is unless given", false, Argument::Kind::WHOLE } };
        std::vector<Argument> named = { { "title", "the window's, such as Console" } };
        named.insert(named.end(), usual.begin(), usual.end());
        const auto finish = [this](const core::Data& started) { return finishCapture(started); };
        const auto captureEditor = [this](const core::Data& given) { return startCapture("", given); };
        const auto captureWindow = [this](const core::Data& given) -> Outcome
        {
            const std::string title = given.get("title").getText();
            return find(title) != nullptr ? startCapture(title, given) : Outcome::failure("there's no window called " + title + "; \"window list\" lists them");
        };
        mCommands.add({ .name = "capture game",
                        .help = "Saves the game's picture, at the size it's drawn",
                        .run = [this](const core::Data& given) { return captureGame(given); },
                        .arguments = usual,
                        .finish = finish });
        mCommands.add({ .name = "capture editor", .help = "Saves a picture of the whole editor", .run = captureEditor, .arguments = usual, .finish = finish });
        mCommands.add({ .name = "capture window",
                        .help = "Saves a picture of one window, opening it for a moment if it's closed or behind another",
                        .run = captureWindow,
                        .arguments = named,
                        .finish = finish });
        addShotCommand();
        addAroundCommand();
        CORE_ASSERT(mCommands.find("capture game") != nullptr);
        CORE_ASSERT(mCommands.find("capture window") != nullptr);
    }

    void Editor::addShotCommand()
    {
        using Kind = Argument::Kind;
        const std::vector<Argument> arguments = { { "path", "the .png file to write, or a new one in .editor/captures unless given", false, Kind::PATH },
                                                  { "from", "where to look from, such as 3,2,5", false },
                                                  { "at", "an object, or a place such as 0,1,0", false },
                                                  { "side", "which side to look from", false, Kind::TEXT, { "top", "bottom", "front", "back", "right", "left" } },
                                                  { "width", "how many pixels across; 1280 unless given", false, Kind::WHOLE },
                                                  { "height", "how many pixels down; 720 unless given", false, Kind::WHOLE },
                                                  { "grid", "whether to show the lines over the ground", false, Kind::FLAG },
                                                  { "show", "one part of what surfaces are like, in place of the light on them", false, Kind::TEXT, nameSurfaceParts() } };
        mCommands.add({ .name = "capture scene",
                        .help = "Saves a picture of the scene from anywhere, or from where the Scene window looks. Given only an object, it's seen whole.",
                        .run = [this](const core::Data& given) { return captureScene(given); },
                        .arguments = arguments,
                        .finish = [this](const core::Data& started) { return finishCapture(started); } });
        CORE_ASSERT(mCommands.find("capture scene") != nullptr);
    }

    Outcome Editor::captureScene(const core::Data& given)
    {
        const SceneWindow* pWindow = static_cast<const SceneWindow*>(find("Scene"));
        if (!CORE_ASSERT(pWindow != nullptr) || getEdits().getWorld() == nullptr || !engine::isWindowOpen())
        {
            return Outcome::failure(mPlayer.isPlaying() ? "the game's scene isn't made of objects" : "there's no scene open");
        }
        const core::Result<SceneCamera> camera = pWindow->findCamera(given);
        const std::int64_t width = given.get("width").getWhole(1280);
        const std::int64_t height = given.get("height").getWhole(720);
        if (!camera.isOk() || std::min(width, height) < 16 || std::max(width, height) > MOST_ACROSS)
        {
            return Outcome::failure(camera.isOk() ? "width and height have to be from 16 to " + std::to_string(MOST_ACROSS) : camera.getError());
        }
        const Outcome started = startCapture("Scene", given);
        if (!started.isOk())
        {
            return started;
        }
        CORE_ASSERT(!mCaptures.empty());
        mCaptures.back().isShot = true;
        mShots.push_back({ mCaptures.back().path, camera.getValue().get(), (int)width, (int)height, given.get("grid").getFlag(), findSurfaceView(given.get("show").getText()), SceneRenderer::FRAMES_TO_SETTLE });
        return started;
    }

    void Editor::drawShots()
    {
        constexpr int FRAMES_TO_REST = 600; // Before what draws them is put away
        if (mShots.empty() && mAround.empty())
        {
            mShotsRested++;
            if (mShotsRested > FRAMES_TO_REST)
            {
                mpShotRenderer.reset();
            }
            return;
        }
        mShotsRested = 0;
        if (mpShotRenderer == nullptr)
        {
            mpShotRenderer = std::make_unique<SceneRenderer>();
        }
        if (mShots.empty())
        {
            drawAround();
            return;
        }
        Shot& shot = mShots.front();
        const objects::World* pWorld = getEdits().getWorld();
        const engine::Vector3 forward = shot.camera.target - shot.camera.position;
        const bool is2D = shot.camera.projection == engine::Projection::ORTHOGRAPHIC && forward.z < -0.999f * length(forward);
        const bool isDrawn = pWorld != nullptr && mpShotRenderer->draw(*pWorld, { .camera = shot.camera, .width = shot.width, .height = shot.height, .hasGrid = shot.hasGrid, .is2D = is2D, .isInStudio = mScene.isPrefab() && !mPlayer.isPlaying(), .part = shot.part, .bounces = mSettings.getBounces() });
        shot.framesLeft--;
        if (isDrawn && shot.framesLeft > 0)
        {
            return;
        }
        const auto it = std::find_if(mCaptures.begin(), mCaptures.end(), [&shot](const Capture& capture) { return capture.path == shot.path && !capture.isTaken; });
        if (CORE_ASSERT(it != mCaptures.end()))
        {
            saveCapture(*it, isDrawn ? mpShotRenderer->getPicture().read() : engine::Image());
        }
        mShots.erase(mShots.begin());
        CORE_ASSERT(mShotsRested == 0);
    }

    std::string Editor::nameCapture(const std::string& what)
    {
        CORE_ASSERT(!what.empty());
        std::string name = what;
        std::transform(name.begin(), name.end(), name.begin(), [](char letter) { return std::isalnum((unsigned char)letter) != 0 ? (char)std::tolower((unsigned char)letter) : '_'; });
        std::string path;
        for (int i = 1; i < MOST_NAMES; i++)
        {
            path = engine::format("%s/captures/%s_%03d.png", mFolder.c_str(), name.c_str(), i);
            const bool isPromised = std::any_of(mCaptures.begin(), mCaptures.end(), [&path](const Capture& capture) { return capture.path == path; });
            std::error_code error;
            if (!isPromised && !std::filesystem::exists(path, error))
            {
                break;
            }
        }
        CORE_ASSERT(!path.empty());
        return path;
    }

    Outcome Editor::captureGame(const core::Data& given)
    {
        if (mPlayer.isRemote())
        {
            return Outcome::failure("the game that it's connected to draws only on its own screen; \"capture scene\" shows its objects");
        }
        if (mPlayer.getGame().getPicture().id == 0)
        {
            return Outcome::failure("the game hasn't drawn anything yet; \"play start\" starts it");
        }
        CORE_ASSERT(mpProject != nullptr);
        const Outcome started = startCapture("Game", given);
        if (started.isOk())
        {
            CORE_ASSERT(!mCaptures.empty());
            saveCapture(mCaptures.back(), mPlayer.getGame().readPicture());
        }
        return started;
    }

    void Editor::saveCapture(Capture& capture, engine::Image picture)
    {
        const std::shared_ptr<engine::Image> pPicture = std::make_shared<engine::Image>(std::move(picture));
        saveCapture(capture, [pPicture, path = capture.path, largest = capture.largest]() { return savePicture(*pPicture, path, largest); });
        CORE_ASSERT(capture.isTaken);
    }

    void Editor::saveCapture(Capture& capture, const std::function<Outcome()>& write)
    {
        CORE_ASSERT(!capture.isTaken);
        capture.isTaken = true;
        const std::shared_ptr<Outcome> pOutcome = std::make_shared<Outcome>(core::Data());
        const auto work = [pOutcome, write]()
        {
            *pOutcome = write();
            return true;
        };
        const auto finish = [this, pOutcome, path = capture.path]()
        {
            const auto it = std::find_if(mCaptures.begin(), mCaptures.end(), [&path](const Capture& other) { return other.path == path && other.isTaken && !other.outcome.has_value(); });
            if (CORE_ASSERT(it != mCaptures.end()))
            {
                it->outcome = *pOutcome;
            }
            if (pOutcome->isOk())
            {
                engine::logInfo("EDITOR: saved a picture to %s", path.c_str());
            }
            else
            {
                engine::logWarning("EDITOR: %s", pOutcome->getError().c_str());
            }
            return true;
        };
        mSaver.run(capture.path, work, finish);
        CORE_ASSERT(!mSaver.isDone());
    }

    Outcome Editor::startCapture(const std::string& title, const core::Data& given)
    {
        const std::int64_t largest = given.get("largest").getWhole();
        const std::string path = given.has("path") ? findPicturePath(given.get("path").getText()) : nameCapture(title.empty() ? "editor" : title);
        if (path.empty() || largest < 0 || largest > INT16_MAX)
        {
            return Outcome::failure(path.empty() ? "pictures can only be .png files" : "largest has to be from 1 to 32767");
        }
        CORE_ASSERT(title.empty() || find(title) != nullptr);
        Capture capture;
        capture.path = path;
        capture.title = title;
        capture.largest = (int)largest;
        mCaptures.push_back(std::move(capture));
        CORE_ASSERT(!mCaptures.empty());
        return core::Data(path);
    }

    bool Editor::bringForward()
    {
        if (mShownNext.empty())
        {
            return false;
        }
        Window* pWindow = find(mShownNext.front());
        if (CORE_ASSERT(pWindow != nullptr))
        {
            show(*pWindow);
        }
        mShownNext.erase(mShownNext.begin());
        return true;
    }

    bool Editor::updateCaptures()
    {
        mSaver.update();
        if (mSaver.isDone() && !mSaver.isEmpty())
        {
            mSaver.clear();
        }
        if (bringForward())
        {
            return false;
        }
        const auto it = std::find_if(mCaptures.begin(), mCaptures.end(), [](const Capture& capture) { return !capture.isTaken && !capture.isShot; });
        if (it == mCaptures.end() || it->title.empty())
        {
            return it != mCaptures.end();
        }
        Window* pWindow = find(it->title);
        if (pWindow == nullptr || it->frames > MOST_FRAMES)
        {
            it->isTaken = true;
            it->outcome = Outcome::failure(it->title + " couldn't be shown");
            return false;
        }
        CORE_ASSERT(it->frames >= 0);
        if (it->frames == 0 && !pWindow->mIsSeen)
        {
            it->wasClosed = !pWindow->mIsOpen;
            for (const std::unique_ptr<Window>& pOther : mWindows)
            {
                if (pOther->mIsSeen)
                {
                    it->seen.push_back(pOther->getTitle());
                }
                it->focused = pOther->mHasFocus ? pOther->getTitle() : it->focused;
            }
            show(*pWindow);
            it->frames = 1;
            return false;
        }
        it->frames++;
        const bool wasSeen = it->frames == 1; // Before it was asked for, so there's nothing to wait for
        CORE_ASSERT(it->frames > 0);
        return pWindow->mIsSeen && (wasSeen || it->frames > FRAMES_TO_SETTLE);
    }

    void Editor::takeCapture(const engine::Image& picture)
    {
        const auto it = std::find_if(mCaptures.begin(), mCaptures.end(), [](const Capture& capture) { return !capture.isTaken && !capture.isShot; });
        if (!CORE_ASSERT(it != mCaptures.end()))
        {
            return;
        }
        if (it->title.empty())
        {
            saveCapture(*it, picture);
            return;
        }
        Window* pWindow = find(it->title);
        if (!CORE_ASSERT(pWindow != nullptr))
        {
            return;
        }
        const std::array<int, 4>& place = pWindow->mPlaceInWindow;
        const engine::Image outside = pWindow->mViewport != 0 ? mHost.readWindow(pWindow->mViewport) : engine::Image();
        const engine::Image& whole = pWindow->mViewport != 0 ? outside : picture;
        saveCapture(*it, whole.isEmpty() ? engine::Image() : whole.getPart(place[0], place[1], std::max(1, place[2]), std::max(1, place[3])));
        if (it->wasClosed)
        {
            pWindow->mIsOpen = false;
        }
        for (const std::string& title : it->seen)
        {
            const Window* pOther = find(title);
            if (pOther != nullptr && !pOther->mIsSeen)
            {
                mShownNext.push_back(title);
            }
        }
        if (!it->focused.empty())
        {
            mShownNext.push_back(it->focused);
        }
        CORE_ASSERT(it->isTaken);
    }

    std::optional<Outcome> Editor::finishCapture(const core::Data& started)
    {
        const std::string path = started.getText();
        CORE_ASSERT(!path.empty());
        const auto it = std::find_if(mCaptures.begin(), mCaptures.end(), [&path](const Capture& capture) { return capture.path == path; });
        if (it == mCaptures.end())
        {
            return Outcome::failure(path + " was never taken");
        }
        if (!it->outcome.has_value())
        {
            return std::nullopt;
        }
        Outcome outcome = *it->outcome;
        mCaptures.erase(it);
        CORE_ASSERT(outcome.isOk() || !outcome.getError().empty());
        return outcome;
    }
}
