#pragma once

#include <cstdint>
#include <memory>
#include <optional>
#include <span>
#include <string>
#include <string_view>
#include <vector>

#include <net/TcpSocket.h>

#include "Identity.h"
#include "Input.h"

namespace moonlight
{
    // One that was paired with this computer, and may connect to it from then on
    struct Phone
    {
        std::string name;
        std::string certificate; // As text
    };

    // What a host has to still know the next time, or nobody would be paired with it any more. The key is a secret.
    struct Kept
    {
        std::string id;
        std::string certificate;
        std::string key;
        std::vector<Phone> phones;
    };

    struct Game
    {
        int id = 0; // Which stays the same for the same game
        std::string title;
        std::string picture; // The bytes of a PNG
    };

    struct HostNews
    {
        enum class Outcome
        {
            NONE, // Of pairing, as nobody has tried yet
            PAIRED,
            WRONG_PIN,
            GAVE_UP // The phone, or whoever was to type it
        };

        bool isReady = false; // Not before it has a key, which takes a moment the first time
        std::string asker; // The address of a phone that shows a PIN, or empty
        Outcome outcome = Outcome::NONE;
        std::vector<std::string> phones; // By name
        std::vector<std::string> heard; // The last few things that were asked, and what went wrong
    };

    // What a phone would like to see of a game that it started
    struct StreamWish
    {
        std::uint32_t number = 0; // Another one each time
        int game = 0;
        std::string phone; // By name
        std::string address; // Of that, which tells which network it came over
        int width = 0;
        int height = 0;
        int rate = 60; // Pictures a second
        int bitsPerSecond = 0;
        std::uint32_t wholesWanted = 0; // How often it asked for a picture that can be shown without those before it
        bool isReady = false; // To be sent pictures, which takes a moment
        int delay = 0; // Milliseconds to the phone and back
        bool isHeardHere = false; // Whether this computer is to play its sound as well
    };

    std::string getComputerName();

    // Lets the Moonlight app on phones, computers and televisions find this computer, pair with it, see its games and show
    // them. It answers on a thread of its own, and only while it's started.
    class Host
    {
    public:
        static constexpr std::uint16_t PORT = 47989; // Where Moonlight looks, and a few after it if something else has that

        struct Settings
        {
            std::string name; // As Moonlight shows it
            net::Reach reach = net::Reach::THIS_COMPUTER; // Only for the network does it also tell everyone there
            std::uint16_t port = PORT;
        };

        Host();
        ~Host();
        Host(const Host&) = delete;
        Host& operator=(const Host&) = delete;

        // With what it kept the last time, or nothing the first time. False when nothing can listen here.
        [[nodiscard]] bool start(const Settings& settings, Kept kept);
        void stop();
        [[nodiscard]] bool isOn() const;
        // Where Moonlight asks first. Others follow from it.
        std::uint16_t getPort() const;

        void setGames(std::vector<Game> games);
        // Why no game can be shown, which Moonlight then says to whoever starts one. Empty when they can be.
        void setTrouble(std::string trouble);

        // While a phone has a game open, or is about to
        std::optional<StreamWish> getStream() const;
        // The next picture for it, as H.264 with all of what it needs. The first has to be whole.
        void sendPicture(std::vector<std::uint8_t> picture, bool isWhole);
        // The next bit of its sound, with a number for the left and one for the right ear by turns. From any thread, as whoever
        // plays it has it on its own. Nothing happens while there's no phone to hear it.
        static constexpr int SOUND_RATE = 48000; // Of those a second
        static constexpr int SOUND_CHANNELS = 2;
        void sendSound(std::span<const float> sound);
        void endStream();
        // What was done there since the last time
        std::vector<Input> takeInput();
        // Shakes a controller there until it's told otherwise, each part from 0 to 1
        void shake(int pad, float heavy, float light);
        // Whether one is to say how it's moved, which it only does once it's asked
        void wantMotion(int pad, bool isWanted);

        HostNews getNews() const;
        // What went wrong with phones since the last time, to show to someone
        std::vector<std::string> takeTroubles();
        // What to keep, whenever that has changed
        std::optional<Kept> takeKept();

        // For the phone that asks. False when none does, or that isn't a PIN; whether it's right is in the news later.
        [[nodiscard]] bool givePin(std::string_view pin, std::string_view name);
        void refuse();
        // False when there's none by that name. What it shows ends too.
        [[nodiscard]] bool forget(std::string_view name);

    private:
        struct Impl;
        std::unique_ptr<Impl> mpImpl;
    };
}
