#pragma once

#include <cstdint>
#include <memory>
#include <optional>
#include <string>
#include <string_view>

#include "Identity.h"

namespace moonlight
{
    // A phone shows four digits, and whoever types them into this computer has both in front of them. From then on each knows
    // the other's certificate. These are the steps to that, in the order the phone asks for them. All of what's sent is
    // written as hexadecimal digits.
    class Pairing
    {
    public:
        enum class Step
        {
            NONE,
            PIN, // Waits for someone to type it
            CHALLENGE,
            RESPONSE,
            SECRET,
            DONE
        };

        explicit Pairing(Identity& identity) : mIdentity(identity) {}

        // False when it makes no sense, as for each step below. It then starts all over.
        [[nodiscard]] bool begin(std::string_view salt, std::string_view certificate);
        // What the phone is given for it, whether it's the right one or not
        std::optional<std::string> givePin(std::string_view pin);
        // Has it show that both know the PIN
        std::optional<std::string> answerChallenge(std::string_view challenge);
        std::optional<std::string> answerResponse(std::string_view response);
        // Whether it's the phone it says it is, with the same PIN
        [[nodiscard]] bool finish(std::string_view secret);
        void stop();

        Step getStep() const { return mStep; }
        // The phone's, as text
        const std::string& getCertificate() const { return mCertificate; }

        static constexpr std::size_t PIN_LENGTH = 4;
        [[nodiscard]] static bool isPin(std::string_view text);

    private:
        Identity& mIdentity;
        Step mStep = Step::NONE;
        std::string mCertificate;
        Bytes mSalt;
        Bytes mKey; // Made of that and the PIN
        Bytes mSecret;
        Bytes mChallenge;
        Bytes mPhoneHash;
    };
}
