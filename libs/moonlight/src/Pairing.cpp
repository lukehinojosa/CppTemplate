#include "moonlight/Pairing.h"

#include <algorithm>

#include "Crypto.h"
#include "core/Assert.h"

namespace moonlight
{
    namespace
    {
        constexpr std::size_t SECRET_SIZE = 16;
        constexpr std::size_t MOST_CERTIFICATE = 8192;
    }

    bool Pairing::isPin(std::string_view text)
    {
        return text.size() == PIN_LENGTH && std::all_of(text.begin(), text.end(), [](char letter) { return letter >= '0' && letter <= '9'; });
    }

    void Pairing::stop()
    {
        mStep = Step::NONE;
        mCertificate.clear();
        mSalt.clear();
        mKey.clear();
        mSecret.clear();
        mChallenge.clear();
        mPhoneHash.clear();
    }

    bool Pairing::begin(std::string_view salt, std::string_view certificate)
    {
        stop();
        const std::optional<Bytes> saltBytes = readHex(salt);
        const std::optional<Bytes> text = readHex(certificate);
        if (!mIdentity.isReady() || !saltBytes.has_value() || saltBytes->size() != SECRET_SIZE || !text.has_value() || text->size() > MOST_CERTIFICATE)
        {
            return false;
        }
        std::string written(text->begin(), text->end());
        Certificate read;
        if (!read.read(written))
        {
            return false;
        }
        mSalt = *saltBytes;
        mCertificate = std::move(written);
        mStep = Step::PIN;
        CORE_ASSERT(!mCertificate.empty());
        return CORE_ASSERT(mKey.empty());
    }

    std::optional<std::string> Pairing::givePin(std::string_view pin)
    {
        if (mStep != Step::PIN || !isPin(pin))
        {
            return std::nullopt;
        }
        mKey = hash({ mSalt, view(pin) });
        mKey.resize(KEY_SIZE);
        mStep = Step::CHALLENGE;
        CORE_ASSERT(mSalt.size() == SECRET_SIZE);
        CORE_ASSERT(mIdentity.isReady());
        return writeHex(view(mIdentity.getCertificate()));
    }

    std::optional<std::string> Pairing::answerChallenge(std::string_view challenge)
    {
        const std::optional<Bytes> given = readHex(challenge);
        const bool isRight = mStep == Step::CHALLENGE && given.has_value() && given->size() == SECRET_SIZE;
        if (!isRight)
        {
            stop();
            return std::nullopt;
        }
        mSecret = mIdentity.makeSecret(SECRET_SIZE);
        mChallenge = mIdentity.makeSecret(SECRET_SIZE);
        Bytes answer = hash({ decryptBlocks(mKey, *given), mIdentity.getSignature(), mSecret });
        answer.insert(answer.end(), mChallenge.begin(), mChallenge.end());
        mStep = Step::RESPONSE;
        CORE_ASSERT(mSecret.size() == SECRET_SIZE && mChallenge.size() == SECRET_SIZE);
        CORE_ASSERT(answer.size() == HASH_SIZE + SECRET_SIZE);
        return writeHex(encryptBlocks(mKey, answer));
    }

    std::optional<std::string> Pairing::answerResponse(std::string_view response)
    {
        const std::optional<Bytes> given = readHex(response);
        const bool isRight = mStep == Step::RESPONSE && given.has_value() && given->size() == HASH_SIZE;
        if (!isRight)
        {
            stop();
            return std::nullopt;
        }
        mPhoneHash = decryptBlocks(mKey, *given);
        Bytes answer = mSecret;
        const Bytes signature = mIdentity.sign(mSecret);
        answer.insert(answer.end(), signature.begin(), signature.end());
        mStep = Step::SECRET;
        CORE_ASSERT(mPhoneHash.size() == HASH_SIZE);
        CORE_ASSERT(answer.size() == SECRET_SIZE + SIGNATURE_SIZE);
        return writeHex(answer);
    }

    bool Pairing::finish(std::string_view secret)
    {
        const std::optional<Bytes> given = readHex(secret);
        Certificate phone;
        const bool isWhole = mStep == Step::SECRET && given.has_value() && given->size() == SECRET_SIZE + SIGNATURE_SIZE && phone.read(mCertificate);
        if (!isWhole)
        {
            stop();
            return false;
        }
        const ByteView own = ByteView(*given).first(SECRET_SIZE);
        const ByteView signature = ByteView(*given).subspan(SECRET_SIZE);
        CORE_ASSERT(mPhoneHash.size() == HASH_SIZE);
        CORE_ASSERT(mChallenge.size() == SECRET_SIZE);
        if (!isSame(hash({ mChallenge, phone.getSignature(), own }), mPhoneHash) || !phone.hasSigned(own, signature))
        {
            stop();
            return false;
        }
        mStep = Step::DONE;
        return true;
    }
}
