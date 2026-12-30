#include "Caller.h"

#include <array>
#include <cstdio>
#include <utility>

#include "Keys.h"
#include "core/Assert.h"

namespace moonlight
{
    using asio::ip::tcp;

    namespace
    {
        constexpr std::size_t MOST_REQUEST = 16384; // A phone's certificate goes in the address it asks for
        constexpr std::chrono::seconds PATIENCE(10); // To ask, and to take the answer
        constexpr std::chrono::minutes LONG_PATIENCE(5);
        constexpr int MOST_READS = 16; // In one go

        int sendBytes(void* pGiven, const unsigned char* pBytes, std::size_t size)
        {
            asio::error_code error;
            const std::size_t count = ((tcp::socket*)pGiven)->write_some(asio::buffer(pBytes, size), error);
            CORE_ASSERT(count <= size);
            return !error ? (int)count : error == asio::error::would_block ? MBEDTLS_ERR_SSL_WANT_WRITE : MBEDTLS_ERR_SSL_CONN_EOF;
        }

        int receiveBytes(void* pGiven, unsigned char* pRoom, std::size_t size)
        {
            asio::error_code error;
            const std::size_t count = ((tcp::socket*)pGiven)->read_some(asio::buffer(pRoom, size), error);
            CORE_ASSERT(count <= size);
            return !error ? (int)count : error == asio::error::would_block ? MBEDTLS_ERR_SSL_WANT_READ : MBEDTLS_ERR_SSL_CONN_EOF;
        }

        [[nodiscard]] bool isWaiting(int result)
        {
            return result == MBEDTLS_ERR_SSL_WANT_READ || result == MBEDTLS_ERR_SSL_WANT_WRITE;
        }
    }

    SecureSetup::SecureSetup(Identity& identity)
    {
        Identity::Impl& own = *identity.mpImpl;
        mbedtls_ssl_config_init(&mConfig);
        CORE_ASSERT(identity.isReady());
        if (mbedtls_ssl_config_defaults(&mConfig, MBEDTLS_SSL_IS_SERVER, MBEDTLS_SSL_TRANSPORT_STREAM, MBEDTLS_SSL_PRESET_DEFAULT) != 0)
        {
            return;
        }
        mbedtls_ssl_conf_rng(&mConfig, mbedtls_ctr_drbg_random, &own.random);
        mbedtls_ssl_conf_min_tls_version(&mConfig, MBEDTLS_SSL_VERSION_TLS1_2);
        mbedtls_ssl_conf_max_tls_version(&mConfig, MBEDTLS_SSL_VERSION_TLS1_2); // The next needs setting up for the whole program
        // Phones sign their own, so whether it's one we know is for us to find out. That it's theirs is still checked.
        mbedtls_ssl_conf_authmode(&mConfig, MBEDTLS_SSL_VERIFY_OPTIONAL);
        mIsReady = identity.isReady() && mbedtls_ssl_conf_own_cert(&mConfig, &own.own, &own.key) == 0;
        CORE_ASSERT(mIsReady);
    }

    SecureSetup::~SecureSetup()
    {
        mbedtls_ssl_config_free(&mConfig);
    }

    Caller::Caller(tcp::socket socket, const SecureSetup* pSetup) : mSocket(std::move(socket)), mEnd(Clock::now() + PATIENCE), mIsSecure(pSetup != nullptr)
    {
        asio::error_code error;
        mSocket.non_blocking(true, error);
        mSocket.set_option(tcp::no_delay(true), error);
        mAddress = mSocket.remote_endpoint(error).address().to_string();
        mOwnAddress = mSocket.local_endpoint(error).address().to_string();
        mbedtls_ssl_init(&mSecure);
        if (pSetup != nullptr)
        {
            CORE_ASSERT(pSetup->isReady());
            mIsGone = mbedtls_ssl_setup(&mSecure, &pSetup->getConfig()) != 0;
            mbedtls_ssl_set_bio(&mSecure, &mSocket, sendBytes, receiveBytes, nullptr);
        }
        mIsGreeted = pSetup == nullptr;
        CORE_ASSERT(mSocket.is_open());
    }

    Caller::~Caller()
    {
        mbedtls_ssl_free(&mSecure);
    }

    void Caller::update()
    {
        CORE_ASSERT(mSent <= mAnswer.size());
        const bool isThere = !mIsGone && Clock::now() < mEnd && greet() && (!mIsGreeted || (receive() && send()));
        mIsGone = !isThere;
        CORE_ASSERT(mReceived.size() <= MOST_REQUEST * 2);
    }

    bool Caller::greet()
    {
        if (mIsGreeted)
        {
            return true;
        }
        CORE_ASSERT(mIsSecure);
        CORE_ASSERT(mTrouble.empty());
        const int result = mbedtls_ssl_handshake(&mSecure);
        mIsGreeted = result == 0;
        if (mIsGreeted || isWaiting(result))
        {
            return true;
        }
        explain(result);
        return false;
    }

    void Caller::explain(int result)
    {
        CORE_ASSERT(result < 0);
        CORE_ASSERT(!mIsGreeted);
        std::array<char, 80> text{};
        if (result == MBEDTLS_ERR_SSL_FATAL_ALERT_MESSAGE)
        {
            const int alert = mSecure.MBEDTLS_PRIVATE(in_msg)[1];
            std::snprintf(text.data(), text.size(), "it didn't accept this computer (alert %d)", alert);
        }
        else if (result == MBEDTLS_ERR_SSL_CONN_EOF)
        {
            std::snprintf(text.data(), text.size(), "it left in the middle of that");
        }
        else
        {
            std::snprintf(text.data(), text.size(), "error -0x%04X", (unsigned int)-result);
        }
        mTrouble = text.data();
        CORE_ASSERT(!mTrouble.empty());
    }

    bool Caller::readSome(std::span<unsigned char> room, std::size_t& count)
    {
        CORE_ASSERT(!room.empty());
        const int result = mIsSecure ? mbedtls_ssl_read(&mSecure, room.data(), room.size()) : receiveBytes(&mSocket, room.data(), room.size());
        count = result > 0 ? (std::size_t)result : 0;
        CORE_ASSERT(count <= room.size());
        return result > 0 || isWaiting(result);
    }

    bool Caller::writeSome(std::string_view text, std::size_t& count)
    {
        CORE_ASSERT(!text.empty());
        const unsigned char* pBytes = (const unsigned char*)text.data();
        const int result = mIsSecure ? mbedtls_ssl_write(&mSecure, pBytes, text.size()) : sendBytes(&mSocket, pBytes, text.size());
        count = result > 0 ? (std::size_t)result : 0;
        CORE_ASSERT(count <= text.size());
        return result > 0 || isWaiting(result);
    }

    // Also while there's nothing left to hear, as that's how to tell that they left
    bool Caller::receive()
    {
        std::array<unsigned char, 4096> part{};
        bool isThere = true;
        std::size_t count = 1;
        for (int i = 0; i < MOST_READS && isThere && count > 0; i++)
        {
            isThere = readSome(part, count);
            mReceived.append((const char*)part.data(), mIsHeard ? 0 : count);
            isThere = isThere && mReceived.size() <= MOST_REQUEST;
        }
        CORE_ASSERT(count <= part.size());
        CORE_ASSERT(mIsGreeted);
        return isThere;
    }

    bool Caller::send()
    {
        bool isThere = true;
        std::size_t count = 1;
        CORE_ASSERT(mSent <= mAnswer.size());
        // Bounded: sends at least a byte each time, or stops
        while (isThere && count > 0 && mSent < mAnswer.size())
        {
            isThere = writeSome(std::string_view(mAnswer).substr(mSent), count);
            mSent += count;
            if (mSent == mAnswer.size()) // It's for them to leave now, or some of it could be lost
            {
                asio::error_code error;
                const int result = mIsSecure ? mbedtls_ssl_close_notify(&mSecure) : 0;
                isThere = isThere && (result == 0 || isWaiting(result));
                mSocket.shutdown(tcp::socket::shutdown_send, error);
            }
        }
        CORE_ASSERT(mSent <= mAnswer.size());
        return isThere;
    }

    std::optional<Request> Caller::takeRequest()
    {
        if (!isWholeRequest(getReceived()))
        {
            return std::nullopt;
        }
        std::optional<Request> request = readRequest(takeReceived());
        mIsGone = !request.has_value();
        CORE_ASSERT(mAnswer.empty());
        return request;
    }

    std::string_view Caller::getReceived() const
    {
        return mIsGone || mIsHeard ? std::string_view() : std::string_view(mReceived);
    }

    std::string Caller::takeReceived()
    {
        CORE_ASSERT(!mIsHeard);
        mIsHeard = true;
        return std::exchange(mReceived, {});
    }

    void Caller::answer(std::string text)
    {
        CORE_ASSERT(mIsHeard);
        CORE_ASSERT(mAnswer.empty() && !text.empty());
        mAnswer = std::move(text);
        mEnd = Clock::now() + PATIENCE;
    }

    void Caller::bePatient()
    {
        CORE_ASSERT(mIsHeard);
        CORE_ASSERT(mAnswer.empty());
        mEnd = Clock::now() + LONG_PATIENCE;
    }

    ByteView Caller::getCertificate() const
    {
        const mbedtls_x509_crt* pShown = mIsSecure && mIsGreeted ? mbedtls_ssl_get_peer_cert(&mSecure) : nullptr;
        return pShown != nullptr ? ByteView(pShown->raw.p, pShown->raw.len) : ByteView();
    }
}
