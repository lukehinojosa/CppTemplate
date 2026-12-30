#include "net/OwnAddresses.h"

#include <algorithm>
#include <array>
#include <cstdint>
#include <string_view>

#define NOMINMAX
#define WIN32_LEAN_AND_MEAN
#include <winsock2.h>
#include <ws2tcpip.h>
// After those two, which it needs
#include <iphlpapi.h>

#include "core/Assert.h"

namespace net
{
    namespace
    {
        constexpr std::size_t MOST_BYTES = 256 * 1024;
        constexpr int MOST_TRIES = 4; // As adapters can come while they're being listed

        std::string narrow(const wchar_t* pText)
        {
            std::array<char, 256> text{};
            CORE_ASSERT(pText != nullptr);
            const int count = WideCharToMultiByte(CP_UTF8, 0, pText, -1, text.data(), (int)text.size(), nullptr, nullptr);
            CORE_ASSERT(count >= 0);
            return count > 0 ? std::string(text.data()) : std::string();
        }

        OwnAddress describe(const IP_ADAPTER_ADDRESSES& adapter)
        {
            OwnAddress own;
            const SOCKADDR* pPlace = adapter.FirstUnicastAddress->Address.lpSockaddr;
            if (!CORE_ASSERT(pPlace != nullptr) || !CORE_ASSERT(pPlace->sa_family == AF_INET))
            {
                return own;
            }
            std::array<char, INET_ADDRSTRLEN> host{};
            const in_addr& address = ((const sockaddr_in*)pPlace)->sin_addr;
            own.host = inet_ntop(AF_INET, &address, host.data(), host.size()) != nullptr ? host.data() : "";
            const bool isPhone = std::wstring_view(adapter.Description).find(L"Apple") != std::wstring_view::npos;
            own.name = isPhone ? "iPhone's cable" : narrow(adapter.FriendlyName);
            own.isLikely = isPhone || adapter.FirstGatewayAddress != nullptr;
            return own;
        }
    }

    std::vector<OwnAddress> listOwnAddresses()
    {
        std::vector<OwnAddress> found;
        std::vector<std::uint8_t> room(32 * 1024);
        ULONG result = ERROR_BUFFER_OVERFLOW;
        for (int i = 0; i < MOST_TRIES && result == ERROR_BUFFER_OVERFLOW && room.size() <= MOST_BYTES; i++)
        {
            ULONG size = (ULONG)room.size();
            constexpr ULONG FLAGS = GAA_FLAG_SKIP_ANYCAST | GAA_FLAG_SKIP_MULTICAST | GAA_FLAG_SKIP_DNS_SERVER | GAA_FLAG_INCLUDE_GATEWAYS;
            result = GetAdaptersAddresses(AF_INET, FLAGS, nullptr, (IP_ADAPTER_ADDRESSES*)room.data(), &size);
            CORE_ASSERT(size > 0 || result != NO_ERROR);
            room.resize(result == ERROR_BUFFER_OVERFLOW ? std::max<std::size_t>(size, room.size() * 2) : room.size());
        }
        if (result != NO_ERROR)
        {
            return found;
        }
        for (const IP_ADAPTER_ADDRESSES* pAdapter = (const IP_ADAPTER_ADDRESSES*)room.data(); pAdapter != nullptr; pAdapter = pAdapter->Next)
        {
            if (pAdapter->OperStatus == IfOperStatusUp && pAdapter->IfType != IF_TYPE_SOFTWARE_LOOPBACK && pAdapter->FirstUnicastAddress != nullptr)
            {
                found.push_back(describe(*pAdapter));
            }
        }
        std::erase_if(found, [](const OwnAddress& own) { return own.host.empty(); });
        std::stable_partition(found.begin(), found.end(), [](const OwnAddress& own) { return own.isLikely; });
        CORE_ASSERT(found.empty() || !found.front().host.empty());
        return found;
    }
}
