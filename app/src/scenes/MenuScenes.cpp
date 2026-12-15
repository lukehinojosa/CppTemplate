#include "MenuScenes.h"

#include <string>

#include <imgui.h>

#include <core/Platform.h>
#include <engine/Display.h>
#include <engine/Draw2D.h>
#include <engine/Game.h>
#include <engine/Headset.h>
#include <engine/Input.h>
#include <engine/Quality.h>
#include <engine/SceneManager.h>
#include <engine/Storage.h>
#include <engine/Tools.h>
#include <engine/Touch.h>

#include "core/Assert.h"

namespace
{
    const engine::SceneTransition kFade = engine::SceneTransition::fade(0.6f);

    // A small window in the middle of the screen, sized to its buttons
    [[nodiscard]] bool beginCentredWindow(const char* name)
    {
        CORE_ASSERT(name != nullptr);
        // ImGui works in GUI units, which its display size is in too
        const ImVec2 screen = ImGui::GetIO().DisplaySize;
        ImGui::SetNextWindowPos({ screen.x / 2, screen.y / 2 + 54.0f }, ImGuiCond_Always, { 0.5f, 0.5f });
        return ImGui::Begin(name, nullptr,
                            ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoMove |
                                ImGuiWindowFlags_NoSavedSettings);
    }

    // Sizes and distances are in GUI units, so the text keeps its place beside ImGui's windows at any resolution
    void drawCentredText(const char* text, float fromMiddle, float size, engine::Color color)
    {
        if (!CORE_ASSERT(text != nullptr) || !CORE_ASSERT(size > 0.0f))
        {
            return;
        }
        const float scale = engine::uiScale();
        const int pixels = (int)(size * scale);
        const int left = (engine::getWindowWidth() - engine::measureText(text, pixels)) / 2;
        engine::drawText(text, left, engine::getWindowHeight() / 2 + (int)(fromMiddle * scale), pixels, color);
    }
}

void TitleScene::onEnter()
{
    mSession.sounds.playMusic("theme");
}

void TitleScene::play()
{
    CORE_ASSERT(mTowerHeight >= 1 && mTowerHeight <= 10);
    mSession.sounds.play("start");
    switchTo("play", mTowerHeight, kFade);
}

void TitleScene::onUpdate(double, double)
{
    if (engine::isKeyPressed(engine::Key::ENTER) || engine::isKeyPressed(engine::Key::SPACE))
    {
        play();
    }
}

void TitleScene::onDraw2D()
{
    CORE_ASSERT(mSession.gamesStarted >= 0);
    CORE_ASSERT(mSession.boxesDropped >= 0);
    drawCentredText(getConfig().title.c_str(), -90.0f, 48.0f, engine::RAYWHITE);
    drawCentredText(engine::touch().isPrimary() ? "Tap Play to start" : "Press Enter to play", -30.0f, 20.0f, engine::GRAY);
    if (mSession.gamesStarted > 0)
    {
        const std::string tally = engine::format("Games this run: %d   Boxes dropped: %d", mSession.gamesStarted, mSession.boxesDropped);
        drawCentredText(tally.c_str(), 124.0f, 20.0f, engine::LIGHTGRAY);
    }
}

void TitleScene::onGui()
{
    CORE_ASSERT(getScenes().getCurrent() == this);
    CORE_ASSERT(mTowerHeight >= 1 && mTowerHeight <= 10);
    if (beginCentredWindow("Title"))
    {
        ImGui::SetNextItemWidth(160.0f);
        ImGui::SliderInt("##height", &mTowerHeight, 1, 10, "Tower of %d", ImGuiSliderFlags_AlwaysClamp);
        drawQualityPicker();
        if (ImGui::Button("Play", { 160.0f, 0.0f }))
        {
            play();
        }
        if (!core::IS_WEB && ImGui::Button("Quit", { 160.0f, 0.0f }))
        {
            requestQuit();
        }
    }
    ImGui::End();
}

void TitleScene::drawQualityPicker()
{
    int level = (int)getQuality().level;
    CORE_ASSERT(level >= 0 && level <= 2);
    ImGui::SetNextItemWidth(160.0f);
    if (!ImGui::Combo("##quality", &level, "Low quality\0Medium quality\0High quality\0"))
    {
        return;
    }
    engine::Quality quality = engine::makeQuality((engine::QualityLevel)level);
    quality.autoResolution = getQuality().autoResolution;
    quality.foveation = getQuality().foveation;
    quality.sharpening = getQuality().sharpening;
    setQuality(quality);
    if (!engine::saveText("quality.txt", engine::getName(quality.level)))
    {
        engine::logWarning("Couldn't save the quality, so it goes back next time");
    }
}

void PauseScene::onUpdate(double, double)
{
    if (mSession.bindings.isPressed(getInput(), "pause"))
    {
        resume();
    }
}

void PauseScene::resume()
{
    mSession.sounds.play("back");
    pop();
}

void PauseScene::onDraw2D()
{
    // In VR this is a panel in the world, and darkening only that looks odd
    if (!getHeadset().isShown())
    {
        engine::drawRectangle(0, 0, engine::getWindowWidth(), engine::getWindowHeight(), engine::fade(engine::BLACK, 0.5f));
    }
    drawCentredText("Paused", -90.0f, 40.0f, engine::RAYWHITE);
}

void PauseScene::onGui()
{
    CORE_ASSERT(getScenes().getCurrent() == this);
    if (beginCentredWindow("Paused"))
    {
        if (ImGui::Button("Resume", { 160.0f, 0.0f }))
        {
            resume();
        }
        if (ImGui::Button("Restart", { 160.0f, 0.0f }))
        {
            // The same value the play scene was started with, so it restarts as it began
            const engine::Scene* pPlay = getScenes().find("play");
            if (CORE_ASSERT(pPlay != nullptr))
            {
                switchTo("play", pPlay->getParameter(), kFade);
            }
        }
        if (ImGui::Button("Title", { 160.0f, 0.0f }))
        {
            switchTo("title", kFade);
        }
        if (!core::IS_WEB && ImGui::Button("Quit", { 160.0f, 0.0f }))
        {
            requestQuit();
        }
    }
    ImGui::End();
}
