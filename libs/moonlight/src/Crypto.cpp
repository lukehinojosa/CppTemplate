#include "Crypto.h"

#include <algorithm>
#include <array>

#include <mbedtls/aes.h>
#include <mbedtls/gcm.h>
#include <mbedtls/sha256.h>

#include "core/Assert.h"

namespace moonlight
{
    namespace
    {
        // -1 when it isn't one
        int readDigit(char letter)
        {
            const char lower = letter >= 'A' && letter <= 'F' ? (char)(letter - 'A' + 'a') : letter;
            return lower >= '0' && lower <= '9' ? lower - '0' : lower >= 'a' && lower <= 'f' ? lower - 'a' + 10 : -1;
        }

        Bytes turnBlocks(ByteView key, ByteView given, int mode)
        {
            if (given.empty() || given.size() % BLOCK_SIZE != 0 || !CORE_ASSERT(key.size() == KEY_SIZE))
            {
                return {};
            }
            Bytes result(given.size());
            mbedtls_aes_context context;
            mbedtls_aes_init(&context);
            const unsigned int bits = (unsigned int)KEY_SIZE * 8;
            bool isDone = (mode == MBEDTLS_AES_ENCRYPT ? mbedtls_aes_setkey_enc(&context, key.data(), bits) : mbedtls_aes_setkey_dec(&context, key.data(), bits)) == 0;
            for (std::size_t i = 0; i < given.size() && isDone; i += BLOCK_SIZE)
            {
                isDone = mbedtls_aes_crypt_ecb(&context, mode, given.data() + i, result.data() + i) == 0;
            }
            mbedtls_aes_free(&context);
            CORE_ASSERT(isDone);
            return isDone ? result : Bytes();
        }
    }

    std::string writeHex(ByteView bytes)
    {
        constexpr std::string_view DIGITS = "0123456789abcdef";
        std::string text;
        text.reserve(bytes.size() * 2);
        for (const std::uint8_t byte : bytes)
        {
            text += DIGITS[byte >> 4];
            text += DIGITS[byte & 15];
        }
        return text;
    }

    std::optional<Bytes> readHex(std::string_view text)
    {
        if (text.size() % 2 != 0)
        {
            return std::nullopt;
        }
        Bytes bytes(text.size() / 2);
        for (std::size_t i = 0; i < bytes.size(); i++)
        {
            const int high = readDigit(text[i * 2]);
            const int low = readDigit(text[i * 2 + 1]);
            if (high < 0 || low < 0)
            {
                return std::nullopt;
            }
            bytes[i] = (std::uint8_t)(high << 4 | low);
        }
        return bytes;
    }

    ByteView view(std::string_view text)
    {
        return { (const std::uint8_t*)text.data(), text.size() };
    }

    Bytes hash(std::initializer_list<ByteView> parts)
    {
        Bytes result(HASH_SIZE);
        mbedtls_sha256_context context;
        mbedtls_sha256_init(&context);
        bool isDone = mbedtls_sha256_starts(&context, 0) == 0;
        for (const ByteView part : parts)
        {
            isDone = isDone && mbedtls_sha256_update(&context, part.data(), part.size()) == 0;
        }
        isDone = isDone && mbedtls_sha256_finish(&context, result.data()) == 0;
        mbedtls_sha256_free(&context);
        CORE_ASSERT(isDone);
        CORE_ASSERT(parts.size() > 0);
        return isDone ? result : Bytes();
    }

    bool isSame(ByteView a, ByteView b)
    {
        if (a.size() != b.size() || a.empty())
        {
            return false;
        }
        unsigned int different = 0;
        for (std::size_t i = 0; i < a.size(); i++) // All of them, so how long it takes says nothing about where they differ
        {
            different |= (unsigned int)(a[i] ^ b[i]);
        }
        return different == 0;
    }

    Bytes encryptBlocks(ByteView key, ByteView plain)
    {
        return turnBlocks(key, plain, MBEDTLS_AES_ENCRYPT);
    }

    Bytes decryptBlocks(ByteView key, ByteView secret)
    {
        return turnBlocks(key, secret, MBEDTLS_AES_DECRYPT);
    }

    Bytes encryptChain(ByteView key, ByteView start, ByteView plain)
    {
        const std::size_t missing = BLOCK_SIZE - plain.size() % BLOCK_SIZE;
        Bytes filled(plain.begin(), plain.end());
        filled.insert(filled.end(), missing, (std::uint8_t)missing);
        std::array<std::uint8_t, BLOCK_SIZE> chain{};
        CORE_ASSERT(key.size() == KEY_SIZE);
        CORE_ASSERT(start.size() == chain.size());
        std::copy_n(start.begin(), chain.size(), chain.begin());
        Bytes secret(filled.size());
        mbedtls_aes_context context;
        mbedtls_aes_init(&context);
        const bool isDone = mbedtls_aes_setkey_enc(&context, key.data(), (unsigned int)key.size() * 8) == 0 &&
                            mbedtls_aes_crypt_cbc(&context, MBEDTLS_AES_ENCRYPT, filled.size(), chain.data(), filled.data(), secret.data()) == 0;
        mbedtls_aes_free(&context);
        return isDone ? secret : Bytes();
    }

    Bytes seal(ByteView key, ByteView number, ByteView plain)
    {
        Bytes sealed(SEAL_SIZE + plain.size());
        mbedtls_gcm_context context;
        CORE_ASSERT(key.size() == KEY_SIZE);
        CORE_ASSERT(!plain.empty());
        mbedtls_gcm_init(&context);
        const bool isDone = mbedtls_gcm_setkey(&context, MBEDTLS_CIPHER_ID_AES, key.data(), (unsigned int)key.size() * 8) == 0 &&
                            mbedtls_gcm_crypt_and_tag(&context, MBEDTLS_GCM_ENCRYPT, plain.size(), number.data(), number.size(), nullptr, 0, plain.data(), sealed.data() + SEAL_SIZE, SEAL_SIZE, sealed.data()) == 0;
        mbedtls_gcm_free(&context);
        return isDone ? sealed : Bytes();
    }

    std::optional<Bytes> unseal(ByteView key, ByteView number, ByteView sealed)
    {
        if (sealed.size() <= SEAL_SIZE)
        {
            return std::nullopt;
        }
        Bytes plain(sealed.size() - SEAL_SIZE);
        mbedtls_gcm_context context;
        CORE_ASSERT(key.size() == KEY_SIZE);
        mbedtls_gcm_init(&context);
        const bool isDone = mbedtls_gcm_setkey(&context, MBEDTLS_CIPHER_ID_AES, key.data(), (unsigned int)key.size() * 8) == 0 &&
                            mbedtls_gcm_auth_decrypt(&context, plain.size(), number.data(), number.size(), nullptr, 0, sealed.data(), SEAL_SIZE, sealed.data() + SEAL_SIZE, plain.data()) == 0;
        mbedtls_gcm_free(&context);
        return isDone ? std::optional<Bytes>(plain) : std::nullopt;
    }
}
