#include "net/LanDiscovery.h"

#include <algorithm>
#include <cstring>

#include "core/Assert.h"

namespace net
{
    namespace
    {
        // Every datagram starts with these bytes, so stray traffic on the port is ignored
        constexpr std::uint8_t MAGIC[4] = { 'L', 'A', 'N', 'D' };
        constexpr std::uint8_t SEARCH = 1;
        constexpr std::uint8_t ANSWER = 2;
        constexpr std::size_t HEADER_SIZE = sizeof(MAGIC) + 1;
        constexpr int MAX_PER_POLL = 256; // Datagrams read in one poll; the rest wait for the next

        bool hasHeader(const std::uint8_t* data, std::size_t size, std::uint8_t kind)
        {
            return size >= HEADER_SIZE && std::memcmp(data, MAGIC, sizeof(MAGIC)) == 0 && data[sizeof(MAGIC)] == kind;
        }

        std::vector<std::uint8_t> makeDatagram(std::uint8_t kind, const std::string& body)
        {
            CORE_ASSERT(body.size() <= kMaxDatagramSize - HEADER_SIZE);
            std::vector<std::uint8_t> datagram(MAGIC, MAGIC + sizeof(MAGIC));
            datagram.push_back(kind);
            datagram.insert(datagram.end(), body.begin(), body.end());
            return datagram;
        }
    }

    bool LanDiscovery::host(const std::string& info, std::uint16_t port)
    {
        if (!CORE_ASSERT(port != 0) || !CORE_ASSERT(info.size() <= kMaxDatagramSize - HEADER_SIZE))
        {
            return false;
        }
        if (info.size() > kMaxDatagramSize - HEADER_SIZE)
        {
            return false;
        }
        mInfo = info;
        return mHostSocket.open(port);
    }

    void LanDiscovery::stopHosting()
    {
        mHostSocket.close();
    }

    bool LanDiscovery::ensureSearchSocket()
    {
        return mSearchSocket.isOpen() || mSearchSocket.open();
    }

    bool LanDiscovery::search(std::uint16_t port)
    {
        if (!CORE_ASSERT(port != 0))
        {
            return false;
        }
        if (!ensureSearchSocket())
        {
            return false;
        }
        std::vector<std::uint8_t> datagram = makeDatagram(SEARCH, "");
        return mSearchSocket.broadcast(port, datagram.data(), datagram.size());
    }

    bool LanDiscovery::query(const Address& to)
    {
        if (!CORE_ASSERT(to.port != 0) || !CORE_ASSERT(!to.host.empty()))
        {
            return false;
        }
        if (!ensureSearchSocket())
        {
            return false;
        }
        std::vector<std::uint8_t> datagram = makeDatagram(SEARCH, "");
        return mSearchSocket.sendTo(to, datagram.data(), datagram.size());
    }

    void LanDiscovery::poll()
    {
        answerSearches();
        collectAnswers();
    }

    void LanDiscovery::answerSearches()
    {
        if (!CORE_ASSERT(mInfo.size() <= kMaxDatagramSize - HEADER_SIZE))
        {
            return;
        }

        std::uint8_t buffer[kMaxDatagramSize];
        Address from;
        for (int i = 0; i < MAX_PER_POLL; i++)
        {
            const std::optional<std::size_t> size = mHostSocket.receive(from, buffer, sizeof(buffer));
            if (!size)
            {
                return;
            }
            CORE_ASSERT(*size <= sizeof(buffer));
            if (hasHeader(buffer, *size, SEARCH))
            {
                const std::vector<std::uint8_t> answer = makeDatagram(ANSWER, mInfo);
                (void)mHostSocket.sendTo(from, answer.data(), answer.size()); // Whoever missed it can search again
            }
        }
    }

    void LanDiscovery::collectAnswers()
    {
        if (!CORE_ASSERT(mServers.size() <= kMaxServers))
        {
            return;
        }

        std::uint8_t buffer[kMaxDatagramSize];
        Address from;
        for (int i = 0; i < MAX_PER_POLL; i++)
        {
            const std::optional<std::size_t> size = mSearchSocket.receive(from, buffer, sizeof(buffer));
            if (!size)
            {
                return;
            }
            CORE_ASSERT(*size <= sizeof(buffer));
            if (!hasHeader(buffer, *size, ANSWER))
            {
                continue;
            }

            const std::string info((const char*)buffer + HEADER_SIZE, *size - HEADER_SIZE);
            const auto existing = std::find_if(mServers.begin(), mServers.end(), [&from](const LanServer& server)
            { return server.address.host == from.host && server.address.port == from.port; });
            if (existing != mServers.end())
            {
                existing->info = info;
            }
            else if (mServers.size() < kMaxServers)
            {
                mServers.push_back(LanServer{ from, info });
            }
        }
    }
}
