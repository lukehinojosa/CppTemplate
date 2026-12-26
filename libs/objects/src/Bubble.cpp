#include "objects/Bubble.h"

#include <algorithm>
#include <cmath>

#include <core/Assert.h>
#include <engine/Camera.h>

#include "objects/Camera.h"
#include "objects/Canvas.h"
#include "objects/Element.h"
#include "objects/World.h"

namespace objects
{
    namespace
    {
        constexpr std::size_t LINES = 6; // Of words
        constexpr std::size_t LONGEST = 30; // Letters
        constexpr engine::Vector2 AREA = { 420.0f, 260.0f }; // In GUI units
        constexpr float UNIT = 0.011f; // Metres, seen from far enough

        // Only when it isn't that yet, as it has to be laid out again
        void write(GameObject& line, const std::string& words)
        {
            Text* pText = line.get<Text>();
            CORE_ASSERT(pText != nullptr);
            line.isActive() != !words.empty() ? line.setActive(!words.empty()) : void();
            if (pText != nullptr && pText->text != words)
            {
                pText->text = words;
                pText->onChanged();
            }
        }
    }

    std::vector<std::string> Bubble::split(const std::string& words, std::size_t longest)
    {
        std::vector<std::string> lines;
        CORE_ASSERT(longest > 0);
        if (words.starts_with('@')) // The game's language has it
        {
            return { words };
        }
        std::size_t at = 0;
        // Bounded: each pass takes at least one letter
        while (at < words.size())
        {
            const std::size_t end = std::min(words.find('\n', at), words.size());
            const std::size_t space = end - at > longest ? words.rfind(' ', at + longest) : end;
            const bool isWhole = space == std::string::npos || space <= at;
            const std::size_t stop = isWhole ? std::min(words.find(' ', at + 1), end) : space;
            lines.push_back(words.substr(at, stop - at));
            at = stop + 1;
        }
        CORE_ASSERT(lines.size() <= words.size());
        return lines;
    }

    void Bubble::make(World& world)
    {
        CORE_ASSERT(world.isPlaying());
        GameObject& board = world.add("Words");
        Canvas& canvas = board.add<Canvas>();
        canvas.place = Canvas::Place::WORLD;
        canvas.facesPlayer = true;
        canvas.area = AREA;
        canvas.isShown = false;
        GameObject& panel = world.add("Panel", &board);
        Panel& around = panel.add<Panel>();
        around.anchor = ui::Anchor::BOTTOM;
        around.gap = 2.0f;
        for (std::size_t i = 0; i <= LINES; i++)
        {
            GameObject& line = world.add(i < LINES ? "Line" : "Hint", &panel);
            Text& text = line.add<Text>();
            text.text.clear();
            text.style = i < LINES ? "text" : "hint";
            line.setActive(false);
        }
        mCanvas = board;
        CORE_ASSERT(panel.getChildren().size() == LINES + 1);
    }

    void Bubble::place(GameObject& over, const Reach& reach, std::size_t lines)
    {
        constexpr float AWAY = 0.0022f; // Of how far off it is, so that it fits the view from up close
        constexpr float ABOVE = 0.15f;
        GameObject* pBoard = mCanvas.get(over.getWorld());
        CORE_ASSERT(pBoard != nullptr);
        CORE_ASSERT(lines <= LINES);
        if (pBoard == nullptr)
        {
            return;
        }
        const engine::Box box = reach.findBox(over.getPlace());
        const Camera* pCamera = over.getWorld().findComponent<Camera>();
        const bool isFlat = pCamera != nullptr && pCamera->isFlat;
        const engine::Vector3 top = { (box.lowest.x + box.highest.x) * 0.5f, box.highest.y + ABOVE, isFlat ? box.highest.z + 0.5f : (box.lowest.z + box.highest.z) * 0.5f };
        const engine::Camera3D* pEye = over.getWorld().getServices().pCamera;
        const float away = pEye != nullptr ? distance(pEye->position, top) : 100.0f;
        const float unit = isFlat ? std::clamp(pCamera->height * 0.0014f, 0.001f, 1.0f) : std::clamp(away * AWAY, 0.002f, UNIT);
        Canvas* pCanvas = pBoard->get<Canvas>();
        CORE_ASSERT(pCanvas != nullptr);
        pCanvas->width = AREA.x * unit;
        pBoard->setWorldPosition(top + engine::Vector3{ 0.0f, AREA.y * unit * 0.5f, 0.0f });
    }

    void Bubble::say(GameObject& over, const Reach& reach, const std::string& words, const std::string& hint)
    {
        World& world = over.getWorld();
        if (words.empty() && hint.empty())
        {
            hide(world);
            return;
        }
        if (mCanvas.get(world) == nullptr)
        {
            make(world);
        }
        GameObject* pBoard = mCanvas.get(world);
        CORE_ASSERT(pBoard != nullptr && !pBoard->getChildren().empty());
        const std::span<GameObject* const> all = pBoard->getChildren().front()->getChildren();
        const std::vector<std::string> lines = split(words, LONGEST);
        for (std::size_t i = 0; i < LINES && all.size() > LINES; i++)
        {
            write(*all[i], i < lines.size() ? lines[i] : std::string());
        }
        all.size() > LINES ? write(*all[LINES], hint) : void();
        place(over, reach, std::min(lines.size(), LINES));
        pBoard->get<Canvas>()->show();
        CORE_ASSERT(pBoard->get<Canvas>()->isShown);
    }

    void Bubble::hide(const World& world)
    {
        const GameObject* pBoard = mCanvas.get(world);
        Canvas* pCanvas = pBoard != nullptr ? pBoard->get<Canvas>() : nullptr;
        CORE_ASSERT(pBoard == nullptr || pCanvas != nullptr);
        pCanvas != nullptr ? pCanvas->hide() : void();
    }

    void Bubble::remove(World& world)
    {
        GameObject* pBoard = mCanvas.get(world);
        CORE_ASSERT(pBoard == nullptr || pBoard->get<Canvas>() != nullptr);
        pBoard != nullptr ? world.remove(*pBoard) : void();
        mCanvas = {};
    }
}
