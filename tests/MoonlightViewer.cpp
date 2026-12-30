#include "MoonlightViewer.h"

#include <array>
#include <cstring>

#include <asio.hpp>
#include <enet/enet.h>

#include "../libs/moonlight/src/Crypto.h"
#include "MoonlightStandIn.h"

namespace
{
    using Bytes = std::vector<std::uint8_t>;
    using asio::ip::udp;

    constexpr std::size_t HEAD = 32; // Ahead of each packet's part of the picture

    std::uint8_t multiply(std::uint8_t a, std::uint8_t b)
    {
        int result = 0;
        int times = a;
        for (int bit = 0; bit < 8; bit++)
        {
            result ^= (b >> bit & 1) != 0 ? times : 0;
            times = times >= 128 ? (times * 2) ^ 0x11D : times * 2;
        }
        return (std::uint8_t)result;
    }

    std::uint8_t invert(std::uint8_t number)
    {
        int other = 1;
        while (other < 255 && multiply(number, (std::uint8_t)other) != 1)
        {
            other++;
        }
        return (std::uint8_t)other;
    }

    void addTimes(Bytes& to, const Bytes& what, std::uint8_t times)
    {
        std::array<std::uint8_t, 256> all{};
        for (std::size_t i = 0; i < all.size(); i++)
        {
            all[i] = multiply((std::uint8_t)i, times);
        }
        for (std::size_t i = 0; i < to.size(); i++)
        {
            to[i] ^= all[what[i]];
        }
    }

    std::uint32_t readNumber(const Bytes& bytes, std::size_t at)
    {
        std::uint32_t number = 0;
        std::memcpy(&number, bytes.data() + at, sizeof(number));
        return number;
    }

    std::string findBetween(const std::string& text, const std::string& start, const std::string& end)
    {
        const std::size_t from = text.find(start);
        return from == std::string::npos ? "" : text.substr(from + start.size(), text.find(end, from + start.size()) - from - start.size());
    }

    std::string talk(std::uint16_t port, const std::string& message)
    {
        asio::io_context context;
        asio::ip::tcp::socket socket(context);
        asio::error_code error;
        socket.connect({ asio::ip::address_v4::loopback(), port }, error);
        std::string answer;
        asio::write(socket, asio::buffer(message), error);
        asio::read(socket, asio::dynamic_buffer(answer), error);
        return answer;
    }
}

std::optional<PictureReader::Picture> PictureReader::take(const Bytes& packet)
{
    expect(packet.size() > HEAD && packet[0] == 0x90);
    const std::uint32_t number = readNumber(packet, 20);
    const std::uint32_t info = readNumber(packet, 28);
    if (number != mNumber)
    {
        expect(number > mNumber);
        mNumber = number;
        mBlocks.clear();
        mIsDone = false;
    }
    if (mIsDone)
    {
        return std::nullopt;
    }
    Block& block = mBlocks[packet[27] >> 4 & 3];
    block.count = info >> 22;
    block.extras = (block.count * (info >> 4 & 0xFF) + 99) / 100;
    expect((info >> 12 & 0x3FF) < block.count + block.extras && packet[26] == 0x10);
    block.pieces[info >> 12 & 0x3FF] = packet;
    const std::size_t blocks = (std::size_t)(packet[27] >> 6) + 1;
    for (std::size_t i = 0; i < blocks; i++)
    {
        if (mBlocks[i].count == 0 || mBlocks[i].pieces.size() < mBlocks[i].count)
        {
            return std::nullopt;
        }
    }
    mIsDone = true;
    return finish(blocks);
}

std::vector<Bytes> PictureReader::makeUp(const Block& block, int& madeUp)
{
    std::vector<Bytes> all(block.count);
    std::vector<std::size_t> missing;
    for (std::size_t i = 0; i < block.count; i++)
    {
        block.pieces.contains(i) ? all[i] = block.pieces.at(i), void() : missing.push_back(i);
    }
    const auto factor = [&block](std::size_t extra, std::size_t piece) { return invert((std::uint8_t)((block.extras + piece) ^ extra)); };
    std::vector<Bytes> factors;
    std::vector<Bytes> sums;
    for (auto it = block.pieces.lower_bound(block.count); it != block.pieces.end() && sums.size() < missing.size(); ++it)
    {
        const std::size_t extra = it->first - block.count;
        Bytes sum = it->second;
        for (std::size_t i = 0; i < block.count; i++)
        {
            if (!all[i].empty())
            {
                addTimes(sum, all[i], factor(extra, i));
            }
        }
        Bytes row;
        for (const std::size_t piece : missing)
        {
            row.push_back(factor(extra, piece));
        }
        factors.push_back(row);
        sums.push_back(sum);
    }
    for (std::size_t i = 0; i < sums.size(); i++)
    {
        std::size_t pivot = i;
        while (pivot + 1 < sums.size() && factors[pivot][i] == 0)
        {
            pivot++;
        }
        std::swap(factors[i], factors[pivot]);
        std::swap(sums[i], sums[pivot]);
        const std::uint8_t scale = invert(factors[i][i]);
        const Bytes row = factors[i];
        const Bytes sum = sums[i];
        factors[i].assign(row.size(), 0);
        sums[i].assign(sum.size(), 0);
        addTimes(factors[i], row, scale);
        addTimes(sums[i], sum, scale);
        for (std::size_t j = 0; j < sums.size(); j++)
        {
            const std::uint8_t times = factors[j][i];
            if (j != i && times != 0)
            {
                addTimes(factors[j], factors[i], times);
                addTimes(sums[j], sums[i], times);
            }
        }
    }
    for (std::size_t i = 0; i < missing.size(); i++)
    {
        all[missing[i]] = sums[i];
    }
    madeUp += (int)missing.size();
    return all;
}

std::optional<PictureReader::Picture> PictureReader::finish(std::size_t blocks)
{
    Picture picture;
    picture.number = mNumber;
    std::vector<Bytes> packets;
    for (std::size_t i = 0; i < blocks; i++)
    {
        for (Bytes& packet : makeUp(mBlocks[i], picture.madeUp))
        {
            packets.push_back(std::move(packet));
        }
    }
    const std::uint32_t first = readNumber(packets.front(), 16) >> 8;
    Bytes bytes;
    for (std::size_t i = 0; i < packets.size(); i++)
    {
        expect(readNumber(packets[i], 16) >> 8 == ((first + (std::uint32_t)i) & 0xFFFFFF));
        expect(packets[i][24] == (1 | (i == 0 ? 4 : 0) | (i + 1 == packets.size() ? 2 : 0)));
        bytes.insert(bytes.end(), packets[i].begin() + HEAD, packets[i].end());
    }
    const std::size_t room = packets.front().size() - HEAD;
    const std::size_t last = (std::size_t)(bytes[4] | bytes[5] << 8);
    expect(bytes[0] == 1 && last > 0 && last <= room);
    picture.isWhole = bytes[3] == 2;
    bytes.resize((packets.size() - 1) * room + last);
    picture.bytes.assign(bytes.begin() + 8, bytes.end());
    return picture;
}

struct MoonlightViewer::Impl
{
    asio::io_context context;
    udp::socket video{ context };
    udp::endpoint computer;
    std::string secret;
    Bytes key;
    ENetHost* pHost = nullptr;
    ENetPeer* pPeer = nullptr;
    PictureReader reader;
    std::vector<PictureReader::Picture> pictures;
    std::vector<Bytes> messages;
    std::uint32_t sent = 0;
    int lossEvery = 0;
    int received = 0;
    bool isConnected = false;
    bool isEnded = false;
    bool isRight = true;

    void close()
    {
        if (pHost != nullptr)
        {
            enet_host_destroy(pHost);
        }
        pHost = nullptr;
        pPeer = nullptr;
        isConnected = false;
        asio::error_code error;
        video.close(error);
    }

    void hear(const Bytes& packet)
    {
        const std::array<std::uint8_t, 16> number = { packet[4] };
        const std::optional<Bytes> plain = moonlight::unseal(key, number, moonlight::ByteView(packet).subspan(8));
        isRight = isRight && packet[0] == 1 && plain.has_value() && plain->size() >= 4;
        isEnded = isEnded || (plain.has_value() && *plain == Bytes{ 0x09, 0x01, 4, 0, 0x80, 0x03, 0x00, 0x23 });
        messages.push_back(plain.value_or(Bytes()));
    }
};

MoonlightViewer::MoonlightViewer() : mpImpl(std::make_unique<Impl>())
{
}

MoonlightViewer::~MoonlightViewer()
{
    mpImpl->close();
}

std::string MoonlightViewer::start(std::uint16_t port, const std::string& game, const std::string& mode, const std::string& command)
{
    Impl& impl = *mpImpl;
    impl.close();
    impl.key = Bytes{ 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16 };
    impl.reader = {};
    impl.isEnded = false;
    const std::string answer = askAsPhone((std::uint16_t)(port - 5), "/" + command + "?appid=" + game + "&mode=" + mode + "&rikey=" + moonlight::writeHex(impl.key) + "&rikeyid=1");
    const std::string url = findBetween(answer, "<sessionUrl0>", "<");
    if (url.empty())
    {
        return findBetween(answer, "status_message=\"", "\"");
    }
    const std::uint16_t place = (std::uint16_t)std::stoi(url.substr(url.rfind(':') + 1));
    const auto say = [&url, place](const std::string& what, const std::string& body)
    {
        const std::string size = body.empty() ? "" : "Content-length: " + std::to_string(body.size()) + "\r\n";
        return talk(place, what + " RTSP/1.0\r\nCSeq: 1\r\nHost: " + url + "\r\n" + size + "\r\n" + body);
    };
    say("OPTIONS " + url, "");
    impl.isRight = say("DESCRIBE " + url, "").find("surround-params=21101") != std::string::npos;
    say("SETUP streamid=audio/0/0", "");
    const std::string video = say("SETUP streamid=video/0/0", "");
    const std::string control = say("SETUP streamid=control/13/0", "");
    const std::string agreed = say("ANNOUNCE streamid=control/13/0", "v=0\r\na=x-nv-video[0].packetSize:1024 \r\na=x-nv-vqos[0].bitStreamFormat:0 \r\na=x-ml-video.configuredBitrateKbps:10000 \r\n");
    say("PLAY /", "");
    if (!agreed.starts_with("RTSP/1.0 200 OK"))
    {
        return "It didn't agree";
    }
    impl.secret = findBetween(video, "X-SS-Ping-Payload: ", "\r");
    impl.computer = { asio::ip::address_v4::loopback(), (std::uint16_t)std::stoi(findBetween(video, "server_port=", "\r")) };
    impl.video.open(udp::v4());
    impl.video.set_option(asio::socket_base::receive_buffer_size(4 * 1024 * 1024));
    impl.video.bind({ asio::ip::address_v4::loopback(), 0 });
    impl.video.non_blocking(true);
    ENetAddress address{};
    enet_address_set_host(&address, "127.0.0.1");
    enet_address_set_port(&address, (enet_uint16)std::stoi(findBetween(control, "server_port=", "\r")));
    impl.pHost = enet_host_create(AF_INET, nullptr, 1, 0, 0, 0);
    impl.pPeer = enet_host_connect(impl.pHost, &address, 1, (enet_uint32)std::stoul(findBetween(control, "X-SS-Connect-Data: ", "\r")));
    return "";
}

void MoonlightViewer::update()
{
    Impl& impl = *mpImpl;
    ENetEvent event{};
    asio::error_code error;
    while (impl.pHost != nullptr && enet_host_service(impl.pHost, &event, 1) > 0)
    {
        impl.isConnected = event.type != ENET_EVENT_TYPE_DISCONNECT;
        if (event.type == ENET_EVENT_TYPE_RECEIVE)
        {
            impl.hear(Bytes(event.packet->data, event.packet->data + event.packet->dataLength));
            enet_packet_destroy(event.packet);
        }
    }
    if (!impl.video.is_open())
    {
        return;
    }
    impl.video.send_to(asio::buffer(impl.secret + "0001"), impl.computer, 0, error);
    Bytes packet(4096);
    udp::endpoint from;
    for (std::size_t size = impl.video.receive_from(asio::buffer(packet), from, 0, error); !error; size = impl.video.receive_from(asio::buffer(packet), from, 0, error))
    {
        impl.isRight = impl.isRight && size == 1024 + 16;
        impl.received++;
        if (impl.lossEvery == 0 || impl.received % impl.lossEvery != 0)
        {
            const std::optional<PictureReader::Picture> picture = impl.reader.take(Bytes(packet.begin(), packet.begin() + (std::ptrdiff_t)size));
            if (picture.has_value())
            {
                impl.pictures.push_back(*picture);
            }
        }
    }
}

std::vector<PictureReader::Picture> MoonlightViewer::takePictures()
{
    return std::exchange(mpImpl->pictures, {});
}

std::vector<Bytes> MoonlightViewer::takeMessages()
{
    return std::exchange(mpImpl->messages, {});
}

void MoonlightViewer::tell(std::uint16_t kind, const Bytes& body)
{
    Bytes plain = { (std::uint8_t)kind, (std::uint8_t)(kind >> 8), (std::uint8_t)body.size(), 0 };
    plain.insert(plain.end(), body.begin(), body.end());
    const std::uint32_t number = mpImpl->sent++;
    const std::array<std::uint8_t, 16> once = { (std::uint8_t)number };
    const Bytes sealed = moonlight::seal(mpImpl->key, once, plain);
    Bytes packet = { 1, 0, (std::uint8_t)(sealed.size() + 4), 0, (std::uint8_t)number, (std::uint8_t)(number >> 8), 0, 0 };
    packet.insert(packet.end(), sealed.begin(), sealed.end());
    enet_peer_send(mpImpl->pPeer, 0, enet_packet_create(packet.data(), packet.size(), ENET_PACKET_FLAG_RELIABLE));
    enet_host_flush(mpImpl->pHost);
}

void MoonlightViewer::setLoss(int every)
{
    mpImpl->lossEvery = every;
}

void MoonlightViewer::leave()
{
    enet_peer_disconnect_now(mpImpl->pPeer, 0);
    mpImpl->close();
}

bool MoonlightViewer::isConnected() const
{
    return mpImpl->isConnected;
}

bool MoonlightViewer::isRight() const
{
    return mpImpl->isRight && mpImpl->reader.isRight();
}

bool MoonlightViewer::isEnded() const
{
    return mpImpl->isEnded;
}
