#include "HostParts.h"

#include <algorithm>
#include <type_traits>

#include <net/OwnAddresses.h>

#include "Crypto.h"
#include "core/Assert.h"

namespace moonlight
{
    using asio::ip::tcp;

    namespace
    {
        constexpr std::size_t ID_SIZE = 8;
        constexpr std::chrono::seconds BETWEEN_LOOKS(10);
        constexpr std::size_t MOST_NAME = 60; // Bytes that fit where it's announced

        [[nodiscard]] bool bind(tcp::acceptor& acceptor, const asio::ip::address_v4& address, std::uint16_t port)
        {
            asio::error_code error;
            acceptor.close(error);
            acceptor.open(tcp::v4(), error);
            if (!error && std::is_same_v<tcp::socket::native_handle_type, int>)
            {
                acceptor.set_option(tcp::acceptor::reuse_address(true), error); // Elsewhere it would let two programs have it
            }
            if (!error)
            {
                acceptor.bind(tcp::endpoint(address, port), error);
            }
            CORE_ASSERT(error || acceptor.is_open());
            return !error;
        }
    }

    std::string getComputerName()
    {
        asio::error_code error;
        const std::string name = asio::ip::host_name(error);
        return error || name.empty() ? "this computer" : name;
    }

    void Shared::say(std::uint16_t kind, Bytes body)
    {
        constexpr std::size_t MOST = 256; // More only pile up when nobody hears them
        CORE_ASSERT(kind != 0);
        CORE_ASSERT(!body.empty());
        const std::lock_guard<std::mutex> lock(mutex);
        if (stream.has_value() && toSay.size() < MOST)
        {
            toSay.push_back({ kind, std::move(body) });
        }
    }

    void Shared::note(std::string text, bool isTrouble)
    {
        constexpr std::size_t MOST = 20;
        CORE_ASSERT(!text.empty());
        const std::lock_guard<std::mutex> lock(mutex);
        if (std::find(news.heard.begin(), news.heard.end(), text) != news.heard.end())
        {
            return;
        }
        if (news.heard.size() >= MOST)
        {
            news.heard.erase(news.heard.begin());
        }
        if (isTrouble && troubles.size() < MOST)
        {
            troubles.push_back(text);
        }
        news.heard.push_back(std::move(text));
        CORE_ASSERT(news.heard.size() <= MOST);
    }

    bool listen(tcp::acceptor& acceptor, std::uint16_t port, net::Reach reach)
    {
        // Windows gives an address of its own to another program that has the same port on all of them
        if (!bind(acceptor, asio::ip::address_v4::any(), port) || (reach == net::Reach::THIS_COMPUTER && !bind(acceptor, asio::ip::address_v4::loopback(), port)))
        {
            return false;
        }
        asio::error_code error;
        acceptor.listen(asio::socket_base::max_listen_connections, error);
        if (!error)
        {
            acceptor.non_blocking(true, error);
        }
        CORE_ASSERT(acceptor.is_open());
        return !error;
    }

    bool prepare(Identity& identity, Shared& shared, const std::atomic<bool>& isStopping)
    {
        Kept kept;
        {
            const std::lock_guard<std::mutex> lock(shared.mutex);
            kept = shared.kept;
        }
        const bool isKept = !kept.id.empty() && identity.read(kept.certificate, kept.key);
        if (!isKept && !identity.make())
        {
            return false;
        }
        const std::lock_guard<std::mutex> lock(shared.mutex);
        if (!isKept)
        {
            shared.kept = { writeHex(identity.makeSecret(ID_SIZE)), identity.getCertificate(), identity.getKey(), {} }; // Phones know it by the old one
            shared.hasChanged = true;
        }
        shared.news.isReady = true;
        CORE_ASSERT(!shared.kept.id.empty());
        CORE_ASSERT(identity.isReady());
        return !isStopping;
    }

    const Phone* findPhone(const std::vector<Phone>& phones, ByteView certificate)
    {
        const auto isIt = [certificate](const Phone& phone)
        {
            Certificate read;
            return read.read(phone.certificate) && isSame(read.getBytes(), certificate);
        };
        const auto it = std::find_if(phones.begin(), phones.end(), isIt);
        CORE_ASSERT(!certificate.empty());
        return it != phones.end() ? &*it : nullptr;
    }

    Presence::Presence(std::string name, const std::string& id, std::uint16_t port)
    {
        mOwn.name = std::move(name);
        mOwn.name.resize(std::min(mOwn.name.size(), MOST_NAME));
        mOwn.host = "editor-" + id;
        mOwn.port = port;
        CORE_ASSERT(!mOwn.name.empty());
        CORE_ASSERT(!id.empty());
    }

    void Presence::update()
    {
        const Clock::time_point now = Clock::now();
        if (now >= mNext)
        {
            mNext = now + BETWEEN_LOOKS;
            std::vector<std::string> addresses;
            for (const net::OwnAddress& own : net::listOwnAddresses())
            {
                addresses.push_back(own.host);
            }
            if (addresses != mAddresses)
            {
                mAddresses = addresses;
                const std::size_t count = mAnnouncer.start(mOwn, addresses);
                CORE_ASSERT(count <= addresses.size());
            }
        }
        mAnnouncer.update();
        CORE_ASSERT(mNext > now);
    }
}
