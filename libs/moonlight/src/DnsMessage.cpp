#include "DnsMessage.h"

#include <algorithm>
#include <initializer_list>
#include <optional>
#include <string_view>

#include "Crypto.h"
#include "core/Assert.h"

namespace moonlight
{
    namespace
    {
        using Name = std::vector<std::string>; // Its parts, such as "engine" and "local"

        constexpr std::size_t HEADER_SIZE = 12;
        constexpr std::size_t MOST_PARTS = 32;
        constexpr std::size_t MOST_LETTERS = 63; // In a part
        constexpr std::size_t MOST_QUESTIONS = 64;
        constexpr std::uint16_t ADDRESS = 1;
        constexpr std::uint16_t POINTER = 12;
        constexpr std::uint16_t TEXT = 16;
        constexpr std::uint16_t SERVICE = 33;
        constexpr std::uint16_t ANYTHING = 255;
        constexpr std::uint16_t INTERNET = 1;
        constexpr std::uint16_t ONLY_ONE = 0x8000; // There's no other by that name, so what was known before is out of date
        constexpr std::uint32_t LASTS = 120; // Seconds

        Name getKind()
        {
            return { "_nvstream", "_tcp", "local" };
        }

        Name getKinds()
        {
            return { "_services", "_dns-sd", "_udp", "local" };
        }

        Name getOwnName(const Announcement& own)
        {
            Name name = getKind();
            name.insert(name.begin(), own.name.substr(0, MOST_LETTERS));
            return name;
        }

        std::uint16_t readPair(ByteView message, std::size_t at)
        {
            return at + 2 <= message.size() ? (std::uint16_t)(message[at] << 8 | message[at + 1]) : (std::uint16_t)0;
        }

        // Moves on past it. Parts can be somewhere before it instead, where another name has the same ones.
        std::optional<Name> readName(ByteView message, std::size_t& at)
        {
            Name name;
            std::size_t place = at;
            bool isElsewhere = false;
            for (std::size_t i = 0; i < MOST_PARTS && place < message.size(); i++)
            {
                const std::size_t size = message[place];
                const std::size_t after = place + 1 + size;
                if (size >= 0xC0)
                {
                    at = isElsewhere ? at : place + 2;
                    isElsewhere = true;
                    place = readPair(message, place) & 0x3FFF;
                    continue;
                }
                if (size > MOST_LETTERS || after > message.size())
                {
                    return std::nullopt;
                }
                if (size == 0)
                {
                    at = isElsewhere ? at : after;
                    return name;
                }
                name.emplace_back(message.begin() + (std::ptrdiff_t)place + 1, message.begin() + (std::ptrdiff_t)after);
                place = after;
            }
            CORE_ASSERT(name.size() <= MOST_PARTS);
            return std::nullopt;
        }

        [[nodiscard]] bool isSameName(const Name& a, const Name& b)
        {
            const auto lower = [](char letter) { return letter >= 'A' && letter <= 'Z' ? (char)(letter - 'A' + 'a') : letter; };
            const auto isSamePart = [&lower](const std::string& x, const std::string& y)
            { return std::equal(x.begin(), x.end(), y.begin(), y.end(), [&lower](char p, char q) { return lower(p) == lower(q); }); };
            return std::equal(a.begin(), a.end(), b.begin(), b.end(), isSamePart);
        }

        void addPair(Bytes& to, std::uint32_t value)
        {
            CORE_ASSERT(value <= 0xFFFF);
            to.push_back((std::uint8_t)(value >> 8));
            to.push_back((std::uint8_t)value);
        }

        void addName(Bytes& to, const Name& name)
        {
            CORE_ASSERT(!name.empty());
            for (const std::string& part : name)
            {
                CORE_ASSERT(!part.empty() && part.size() <= MOST_LETTERS);
                to.push_back((std::uint8_t)part.size());
                to.insert(to.end(), part.begin(), part.end());
            }
            to.push_back(0);
        }

        void addRecord(Bytes& to, const Name& name, std::uint16_t type, std::uint16_t kind, std::uint32_t seconds, const Bytes& data)
        {
            addName(to, name);
            addPair(to, type);
            addPair(to, kind);
            addPair(to, seconds >> 16);
            addPair(to, seconds & 0xFFFF);
            addPair(to, (std::uint32_t)data.size());
            to.insert(to.end(), data.begin(), data.end());
            CORE_ASSERT(to.size() > data.size());
        }

        Bytes makeAnswer(std::uint32_t records)
        {
            Bytes message;
            addPair(message, 0);
            addPair(message, 0x8400); // An answer, from the one who knows
            addPair(message, 0);
            addPair(message, records);
            addPair(message, 0);
            addPair(message, 0);
            CORE_ASSERT(message.size() == HEADER_SIZE);
            return message;
        }
    }

    DnsQuestion readQuestion(ByteView message, const Announcement& own)
    {
        DnsQuestion wanted;
        const std::size_t count = std::min<std::size_t>(readPair(message, 4), MOST_QUESTIONS);
        if (message.size() < HEADER_SIZE || (message[2] & 0xF8) != 0) // An answer, or something else entirely
        {
            return wanted;
        }
        std::size_t at = HEADER_SIZE;
        for (std::size_t i = 0; i < count; i++)
        {
            const std::optional<Name> name = readName(message, at);
            if (!name.has_value() || at + 4 > message.size())
            {
                return wanted;
            }
            const std::uint16_t type = readPair(message, at);
            const auto isAbout = [&name, type](const Name& other, std::initializer_list<std::uint16_t> types)
            { return isSameName(*name, other) && (type == ANYTHING || std::find(types.begin(), types.end(), type) != types.end()); };
            wanted.isForUs = wanted.isForUs || isAbout(getKind(), { POINTER }) || isAbout(getOwnName(own), { SERVICE, TEXT }) || isAbout({ own.host, "local" }, { ADDRESS });
            wanted.isForKinds = wanted.isForKinds || isAbout(getKinds(), { POINTER });
            at += 4;
        }
        CORE_ASSERT(at <= message.size());
        CORE_ASSERT(!own.host.empty());
        return wanted;
    }

    Bytes writeAnnouncement(const Announcement& own, bool isLeaving)
    {
        const std::uint32_t seconds = isLeaving ? 0 : LASTS;
        const Name name = getOwnName(own);
        const Name host = { own.host, "local" };
        Bytes pointer;
        addName(pointer, name);
        Bytes service(4); // Neither before nor after any others
        addPair(service, own.port);
        addName(service, host);
        Bytes message = makeAnswer(4);
        CORE_ASSERT(own.port != 0);
        CORE_ASSERT(!own.name.empty());
        addRecord(message, getKind(), POINTER, INTERNET, seconds, pointer);
        addRecord(message, name, SERVICE, INTERNET | ONLY_ONE, seconds, service);
        addRecord(message, name, TEXT, INTERNET | ONLY_ONE, seconds, { 0 });
        addRecord(message, host, ADDRESS, INTERNET | ONLY_ONE, seconds, { own.address.begin(), own.address.end() });
        return message;
    }

    Bytes writeKind()
    {
        Bytes pointer;
        addName(pointer, getKind());
        Bytes message = makeAnswer(1);
        addRecord(message, getKinds(), POINTER, INTERNET, LASTS, pointer);
        CORE_ASSERT(message.size() > HEADER_SIZE);
        return message;
    }
}
