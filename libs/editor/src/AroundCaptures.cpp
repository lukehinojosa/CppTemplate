#include <algorithm>
#include <cstdint>
#include <filesystem>
#include <memory>
#include <utility>

#include <core/Assert.h>
#include <engine/Tools.h>

#include "AroundShots.h"
#include "SceneRenderer.h"
#include "SurfaceParts.h"
#include "editor/Editor.h"

// Pictures of an object from every side, on one sheet
namespace editor
{
    namespace
    {
        using Outcome = core::Result<core::Data>;
        using objects::GameObject;

        constexpr int USUAL_SIZE = 480; // Pixels
        constexpr int LEAST_SIZE = 64;
        constexpr int MOST_SIZE = 2048;
        constexpr int LETTERS = 20; // Pixels tall
        constexpr int LABEL_HEIGHT = 28;

        // What one was taken without, such as "Wall, Roof and 3 more"
        std::string describeHidden(const std::vector<const GameObject*>& objects)
        {
            constexpr std::size_t MOST_NAMED = 3;
            std::string text;
            for (std::size_t i = 0; i < std::min(objects.size(), MOST_NAMED); i++)
            {
                CORE_ASSERT(objects[i] != nullptr);
                text += (text.empty() ? "" : ", ") + objects[i]->getName();
            }
            return objects.size() > MOST_NAMED ? text + " and " + std::to_string(objects.size() - MOST_NAMED) + " more" : text;
        }

        engine::Image makeLabel(const engine::Font& font, std::string text, int width)
        {
            constexpr float EDGE = 8.0f;
            engine::Image label(width, LABEL_HEIGHT, { 34, 36, 40, 255 });
            CORE_ASSERT(!text.empty());
            const float room = (float)width - EDGE * 2.0f;
            std::string shown = text;
            // Bounded: by how long the text is
            while (!text.empty() && engine::measureText(font, shown.c_str(), (float)LETTERS).x > room)
            {
                text.pop_back();
                shown = text + "...";
            }
            engine::drawText(label, font, shown.c_str(), { EDGE, (float)(LABEL_HEIGHT - LETTERS) * 0.5f }, (float)LETTERS, { 235, 236, 238, 255 });
            return label;
        }

        // The file for one of them, beside the sheet: barn.png has barn_front.png
        std::string nameEach(const std::string& path, const std::string& side)
        {
            std::string name;
            for (const char letter : side)
            {
                name += letter == ' ' ? std::string("_") : letter == ',' ? std::string() : std::string(1, letter);
            }
            const std::filesystem::path sheet(path);
            CORE_ASSERT(!name.empty());
            return (sheet.parent_path() / (sheet.stem().string() + "_" + name + ".png")).generic_string();
        }

        // In the background
        Outcome saveAround(std::vector<SheetPart>& parts, const std::vector<std::string>& notes, const std::string& path, int largest, bool hasEach)
        {
            engine::Image sheet = makeSheet(parts, ANGLES_ACROSS);
            Outcome saved = savePicture(sheet, path, largest);
            CORE_ASSERT(parts.size() == notes.size());
            core::Data pictures = core::Data::makeList();
            for (std::size_t i = 0; i < parts.size() && saved.isOk(); i++)
            {
                core::Data picture = core::Data::makeGroup();
                picture.set("side", getAngles()[i].pName);
                if (!notes[i].empty())
                {
                    picture.set("without", notes[i]);
                }
                if (hasEach)
                {
                    const std::string own = nameEach(path, getAngles()[i].pName);
                    const Outcome each = savePicture(parts[i].picture, own, 0);
                    saved = each.isOk() ? saved : each;
                    picture.set("path", own);
                }
                pictures.add(std::move(picture));
            }
            if (!saved.isOk())
            {
                return saved;
            }
            core::Data answer = saved.getValue();
            answer.set("pictures", std::move(pictures));
            CORE_ASSERT(answer.has("path"));
            return answer;
        }
    }

    void Editor::addAroundCommand()
    {
        using Kind = Argument::Kind;
        const std::vector<Argument> arguments = { { "object", "its name, path or id; what's chosen unless given", false },
                                                  { "path", "the .png file to write, or a new one in .editor/captures unless given", false, Kind::PATH },
                                                  { "size", "how many pixels each picture is across and down; 480 unless given", false, Kind::WHOLE },
                                                  { "largest", "the most pixels the whole sheet can be across or down, or as it is unless given", false, Kind::WHOLE },
                                                  { "alone", "whether to leave out everything else, with a light that follows the camera", false, Kind::FLAG },
                                                  { "each", "whether to write each picture to a file of its own too, such as barn_front.png", false, Kind::FLAG },
                                                  { "show", "one part of what surfaces are like, in place of the light on them", false, Kind::TEXT, nameSurfaceParts() } };
        mCommands.add({ .name = "capture object",
                        .help = "Saves twelve pictures of an object on one sheet: from every side, above and below. What hides it from a side is left out there, and a game stands still meanwhile.",
                        .run = [this](const core::Data& given) { return captureObject(given); },
                        .arguments = arguments,
                        .finish = [this](const core::Data& started) { return finishCapture(started); } });
        CORE_ASSERT(mCommands.find("capture object") != nullptr);
    }

    std::vector<const GameObject*> Editor::findSeen(const Edits::Ids& ids)
    {
        std::vector<const GameObject*> seen;
        for (const objects::Id id : ids)
        {
            GameObject* pObject = getEditsWith(id).find(id);
            const std::vector<GameObject*> inside = pObject != nullptr ? objects::World::list(*pObject) : std::vector<GameObject*>();
            std::copy_if(inside.begin(), inside.end(), std::back_inserter(seen), [](const GameObject* pEach) { return pEach->isInUse(); });
        }
        CORE_ASSERT(seen.empty() || !ids.empty());
        return seen;
    }

    Outcome Editor::captureObject(const core::Data& given)
    {
        const core::Result<Edits::Ids> ids = findNamed(given.get("object").getText());
        if (!ids.isOk())
        {
            return Outcome::failure(ids.getError());
        }
        const std::vector<const GameObject*> seen = findSeen(ids.getValue());
        const std::int64_t size = given.get("size").getWhole(USUAL_SIZE);
        if (seen.empty() || size < LEAST_SIZE || size > MOST_SIZE)
        {
            return Outcome::failure(seen.empty() ? "it's turned off, so there's nothing to see" : engine::format("size has to be from %d to %d", LEAST_SIZE, MOST_SIZE));
        }
        if (!engine::isWindowOpen()) // As in a test
        {
            return Outcome::failure("there's no window to draw it with");
        }
        core::Data named = given;
        if (!given.has("path"))
        {
            named.set("path", nameCapture(seen.front()->getName()));
        }
        Outcome started = startCapture("Scene", named);
        if (!started.isOk())
        {
            return started;
        }
        CORE_ASSERT(!mCaptures.empty());
        mCaptures.back().isShot = true;
        AroundCapture around;
        around.path = mCaptures.back().path;
        around.ids = ids.getValue();
        around.size = (int)size;
        around.largest = mCaptures.back().largest;
        around.isAlone = given.get("alone").getFlag();
        around.hasEach = given.get("each").getFlag();
        around.part = findSurfaceView(given.get("show").getText());
        mAround.push_back(std::make_unique<AroundCapture>(std::move(around)));
        return started;
    }

    void Editor::aimAround(AroundCapture& around, const std::vector<const GameObject*>& wanted)
    {
        const std::size_t next = around.parts.size();
        CORE_ASSERT(next < getAngles().size() && !wanted.empty());
        if (around.cameras.empty())
        {
            around.isHolding = mPlayer.getState() == Player::State::PLAYING;
            if (around.isHolding)
            {
                mPlayer.setPaused(true);
            }
            around.font = engine::Font::makePlain(LETTERS);
            const std::vector<engine::Vector3> corners = findCorners(wanted);
            const float turn = around.ids.size() == 1 ? findTurn(*wanted.front()) : 0.0f;
            for (const Angle& angle : getAngles())
            {
                around.cameras.push_back(fitCamera({ angle.facing.turn + turn, angle.facing.tilt }, corners));
            }
        }
        std::vector<const objects::World*> worlds;
        for (const Edits* pEdits : listEdits())
        {
            worlds.push_back(pEdits->getWorld());
        }
        const std::vector<const GameObject*> hidden = around.isAlone ? std::vector<const GameObject*>() : findInTheWay(worlds, ObjectSet(wanted.begin(), wanted.end()), around.cameras[next]);
        around.hidden.clear();
        for (const GameObject* pObject : hidden)
        {
            around.hidden.insert(pObject->getId().value);
        }
        around.notes.push_back(describeHidden(hidden));
        around.framesLeft = SceneRenderer::FRAMES_TO_SETTLE;
        CORE_ASSERT(around.notes.size() == next + 1);
    }

    void Editor::drawAround()
    {
        CORE_ASSERT(!mAround.empty() && mpShotRenderer != nullptr);
        AroundCapture& around = *mAround.front();
        const std::vector<const GameObject*> wanted = findSeen(around.ids);
        const objects::World* pWorld = getEdits().getWorld();
        around.pWorld = around.cameras.empty() ? pWorld : around.pWorld;
        if (wanted.empty() || pWorld == nullptr || pWorld != around.pWorld)
        {
            endAround("it was gone, or the game started or stopped, before all of its pictures were taken");
            return;
        }
        if (around.framesLeft == 0)
        {
            aimAround(around, wanted);
        }
        const std::size_t next = around.parts.size();
        SceneRenderer::Shot shot = { .camera = around.cameras[next], .width = around.size, .height = around.size };
        shot.isInStudio = around.isAlone || (mScene.isPrefab() && !mPlayer.isPlaying());
        shot.isAlone = around.isAlone;
        shot.part = around.part;
        shot.bounces = mSettings.getBounces();
        if (around.isAlone)
        {
            shot.leftOut = [kept = ObjectSet(wanted.begin(), wanted.end())](const GameObject& object) { return !kept.contains(&object); };
        }
        else if (!around.hidden.empty())
        {
            shot.leftOut = [&around](const GameObject& object) { return around.hidden.contains(object.getId().value); };
        }
        if (!mpShotRenderer->draw(*pWorld, shot))
        {
            endAround("there's no room on the graphics card for its pictures");
            return;
        }
        around.framesLeft--;
        if (around.framesLeft > 0)
        {
            return;
        }
        const std::string& note = around.notes[next];
        around.parts.push_back({ mpShotRenderer->getPicture().read(), makeLabel(around.font, getAngles()[next].pName + (note.empty() ? std::string() : ", without " + note), around.size) });
        if (around.parts.size() == getAngles().size())
        {
            endAround({});
        }
    }

    void Editor::endAround(const std::string& problem)
    {
        CORE_ASSERT(!mAround.empty());
        const std::shared_ptr<AroundCapture> pAround = std::move(mAround.front());
        mAround.erase(mAround.begin());
        if (pAround->isHolding && mPlayer.isPaused())
        {
            mPlayer.setPaused(false);
        }
        const auto it = std::find_if(mCaptures.begin(), mCaptures.end(), [&pAround](const Capture& capture) { return capture.path == pAround->path && !capture.isTaken; });
        if (!CORE_ASSERT(it != mCaptures.end()))
        {
            return;
        }
        if (!problem.empty())
        {
            it->isTaken = true;
            it->outcome = Outcome::failure(problem);
            engine::logWarning("EDITOR: %s", problem.c_str());
            return;
        }
        const std::shared_ptr<std::vector<SheetPart>> pParts = std::make_shared<std::vector<SheetPart>>(std::move(pAround->parts));
        const auto make = [pParts, notes = pAround->notes, path = pAround->path, largest = pAround->largest, hasEach = pAround->hasEach]() { return saveAround(*pParts, notes, path, largest, hasEach); };
        saveCapture(*it, make);
    }
}
