#pragma once

#include <cstdint>
#include <memory>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

#include <net/TcpSocket.h>

#include "Identity.h"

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
    };

    std::string getComputerName();

    // Lets the Moonlight app on phones, computers and televisions find this computer, pair with it and see its games. It
    // answers on a thread of its own, and only while it's started.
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

        HostNews getNews() const;
        // What to keep, whenever that has changed
        std::optional<Kept> takeKept();

        // For the phone that asks. False when none does, or that isn't a PIN; whether it's right is in the news later.
        [[nodiscard]] bool givePin(std::string_view pin, std::string_view name);
        void refuse();
        // False when there's none by that name
        [[nodiscard]] bool forget(std::string_view name);

    private:
        struct Impl;
        std::unique_ptr<Impl> mpImpl;
    };
}
