#pragma once

#include <string>
#include <vector>

#include <core/Data.h>
#include <core/Result.h>
#include <moonlight/Host.h>
#include <net/OwnAddresses.h>

#include "MoonlightStream.h"

namespace editor
{
    class Commands;
    class Editor;

    // The part of the Phone window for the Moonlight app: it's found there while this is on, paired with by a PIN, and shows the
    // game. Whoever is paired is kept for whoever uses this computer rather than in a project, along with a key that nobody else may have.
    class MoonlightPanel
    {
    public:
        void onCommands(Commands& commands, Editor& editor);
        void save(core::Data& data) const;
        void load(const core::Data& data);

        void update(Editor& editor, float dt);
        // Before the window closes
        void close() { mStream.close(); }
        void draw(Editor& editor);
        // Whether a phone began to ask for its PIN, which is only said once
        [[nodiscard]] bool takeAsked();
        // Whether the game's picture is Moonlight's right now
        [[nodiscard]] bool isStreaming() const { return mStream.isOn(); }

    private:
        using Outcome = core::Result<core::Data>;

        void addPairingCommands(Commands& commands);
        Outcome start(net::Reach reach, const Editor& editor);
        void stop();
        void offerGames(const Editor& editor);
        void keep();
        core::Data describe() const;
        // How to add this computer by hand there
        std::string writeAddress(const net::OwnAddress& place) const;
        void drawStart(Editor& editor);
        void drawPlaces();
        void drawStream(Editor& editor, const moonlight::StreamWish& stream) const;
        void drawAsker(Editor& editor, const moonlight::HostNews& news);
        void drawPhones(Editor& editor, const moonlight::HostNews& news) const;

        moonlight::Host mHost;
        MoonlightStream mStream;
        std::string mName; // This computer's, there
        std::string mFile; // What's kept, with the key in it
        std::string mOffered; // The project whose game is offered
        std::vector<net::OwnAddress> mPlaces;
        std::string mAsker; // The last that was seen
        std::string mPin; // As it's typed
        std::string mPhoneName;
        bool mHasAsked = false;
        bool mIsForNetwork = true;
    };
}
