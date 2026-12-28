#pragma once

#include <functional>
#include <string>
#include <utility>
#include <vector>

#include "engine/Loader.h"

// Loads what's been edited again while the game runs. All of it is for the main thread.
namespace engine::live
{
    // Does nothing in browsers and on Android, whose games are packed with their files
    void start();
    void stop();
    // Goes on whatever stops, for an editor whose games come and go
    void keepGoing(bool isKept);
    [[nodiscard]] bool isOn();
    // Every frame
    void update();
    // Goes up whenever something was edited, and once it's been loaded again
    int countReloads();

    // Something to do when a file is edited, for as long as this lasts
    class Watch
    {
    public:
        Watch() = default;
        Watch(const std::string& path, std::function<void()> onEdited) : Watch(std::vector<std::string>{ path }, std::move(onEdited)) {}
        // When any of them is
        Watch(const std::vector<std::string>& paths, std::function<void()> onEdited);
        ~Watch();
        Watch(Watch&& other) noexcept : mToken(std::exchange(other.mToken, 0)) {}
        Watch& operator=(Watch&& other) noexcept
        {
            std::swap(mToken, other.mToken);
            return *this;
        }

        // These from now on, in place of those before
        void setPaths(const std::vector<std::string>& paths);
        int getToken() const { return mToken; }

    private:
        int mToken = 0;
    };

    // False once it's gone, which what's read in the background can be too late for
    [[nodiscard]] bool isWatched(int token);
    // For reading files in, without stopping the game
    Loader& getLoader();

    // In Shader.cpp: what a shader's file now makes, for every shader in use that came from it
    void replaceShaders(const std::string& file, const std::string& made);
    // The same for compute shaders, in ComputeShader.cpp, and how many there were
    int replaceComputeShaders(const std::string& file, const std::string& made);
    // The first line of what's made from a file says which one it was
    [[nodiscard]] bool isMadeFrom(const std::string& made, const std::string& file);
}
