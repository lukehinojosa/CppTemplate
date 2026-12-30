#pragma once

#include <initializer_list>
#include <optional>
#include <string>
#include <string_view>

#include "moonlight/Identity.h"

// What pairing is made of, from Mbed TLS
namespace moonlight
{
    constexpr std::size_t HASH_SIZE = 32;
    constexpr std::size_t KEY_SIZE = 16;
    constexpr std::size_t BLOCK_SIZE = 16;
    constexpr std::size_t SIGNATURE_SIZE = 256;

    std::string writeHex(ByteView bytes);
    // Nothing when there's anything else in it
    std::optional<Bytes> readHex(std::string_view text);

    ByteView view(std::string_view text);
    // Of all of them, one after the other. Empty if it couldn't.
    Bytes hash(std::initializer_list<ByteView> parts);
    [[nodiscard]] bool isSame(ByteView a, ByteView b);

    // Whole blocks, each by itself, which is how Moonlight has it for pairing. Empty if it couldn't.
    Bytes encryptBlocks(ByteView key, ByteView plain);
    Bytes decryptBlocks(ByteView key, ByteView secret);
}
