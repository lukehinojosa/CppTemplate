#include "net/OwnAddresses.h"

#include <algorithm>
#include <array>
#include <string_view>

#include <arpa/inet.h>
#include <ifaddrs.h>
#include <net/if.h>
#include <netinet/in.h>

#include "core/Assert.h"

namespace net
{
    namespace
    {
        constexpr std::array<std::string_view, 5> INNER = { "docker", "br-", "veth", "virbr", "vmnet" }; // Between programs on this computer
        constexpr int MOST_LISTED = 1024;
    }

    std::vector<OwnAddress> listOwnAddresses()
    {
        std::vector<OwnAddress> found;
        ifaddrs* pFirst = nullptr;
        if (getifaddrs(&pFirst) != 0)
        {
            return found;
        }
        CORE_ASSERT(pFirst != nullptr);
        int count = 0;
        for (const ifaddrs* pOne = pFirst; pOne != nullptr && count < MOST_LISTED; pOne = pOne->ifa_next, count++)
        {
            const bool isUp = (pOne->ifa_flags & IFF_UP) != 0 && (pOne->ifa_flags & IFF_LOOPBACK) == 0;
            if (!isUp || pOne->ifa_addr == nullptr || pOne->ifa_addr->sa_family != AF_INET)
            {
                continue;
            }
            std::array<char, INET_ADDRSTRLEN> host{};
            const in_addr& address = ((const sockaddr_in*)pOne->ifa_addr)->sin_addr;
            if (inet_ntop(AF_INET, &address, host.data(), host.size()) != nullptr)
            {
                const std::string_view name = pOne->ifa_name;
                const bool isInner = std::any_of(INNER.begin(), INNER.end(), [name](std::string_view start) { return name.starts_with(start); });
                found.push_back({ std::string(name), host.data(), !isInner });
            }
        }
        freeifaddrs(pFirst);
        std::stable_partition(found.begin(), found.end(), [](const OwnAddress& own) { return own.isLikely; });
        CORE_ASSERT(found.empty() || !found.front().host.empty());
        return found;
    }
}
