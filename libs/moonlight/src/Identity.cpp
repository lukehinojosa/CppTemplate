#include "moonlight/Identity.h"

#include <array>

#include <mbedtls/oid.h>
#include <mbedtls/rsa.h>
#include <mbedtls/sha256.h>

#include "Crypto.h"
#include "Keys.h"
#include "core/Assert.h"

namespace moonlight
{
    namespace
    {
        constexpr unsigned int KEY_BITS = 2048; // Moonlight takes no others
        constexpr std::size_t MOST_TEXT = 4096;
        constexpr const char* NAME = "CN=CppTemplate Editor";
        constexpr const char* FROM = "20200101000000";
        constexpr const char* UNTIL = "20460101000000";

        [[nodiscard]] bool isRightKind(const mbedtls_pk_context& key)
        {
            return mbedtls_pk_get_type(&key) == MBEDTLS_PK_RSA && mbedtls_pk_get_bitlen(&key) == KEY_BITS;
        }

        // Empty if it couldn't
        std::string writeCertificate(mbedtls_pk_context& key, mbedtls_ctr_drbg_context& random)
        {
            std::array<unsigned char, 16> serial{};
            std::array<unsigned char, MOST_TEXT> text{};
            mbedtls_x509write_cert writer;
            mbedtls_x509write_crt_init(&writer);
            mbedtls_x509write_crt_set_version(&writer, MBEDTLS_X509_CRT_VERSION_3);
            mbedtls_x509write_crt_set_md_alg(&writer, MBEDTLS_MD_SHA256);
            mbedtls_x509write_crt_set_subject_key(&writer, &key);
            mbedtls_x509write_crt_set_issuer_key(&writer, &key);
            bool isDone = mbedtls_ctr_drbg_random(&random, serial.data(), serial.size()) == 0;
            serial[0] = (unsigned char)((serial[0] & 0x7F) | 0x40); // It has to be above nought, and as long as it says
            isDone = isDone && mbedtls_x509write_crt_set_serial_raw(&writer, serial.data(), serial.size()) == 0;
            isDone = isDone && mbedtls_x509write_crt_set_validity(&writer, FROM, UNTIL) == 0;
            isDone = isDone && mbedtls_x509write_crt_set_subject_name(&writer, NAME) == 0 && mbedtls_x509write_crt_set_issuer_name(&writer, NAME) == 0;
            // It vouches for nobody else. With nothing said at all it would have an empty list, which Apple's phones may not take.
            isDone = isDone && mbedtls_x509write_crt_set_basic_constraints(&writer, 0, -1) == 0;
            isDone = isDone && mbedtls_x509write_crt_pem(&writer, text.data(), text.size(), mbedtls_ctr_drbg_random, &random) == 0;
            mbedtls_x509write_crt_free(&writer);
            CORE_ASSERT(isDone);
            CORE_ASSERT(text.back() == 0);
            return isDone ? std::string((const char*)text.data()) : std::string();
        }
    }

    Certificate::Certificate() : mpImpl(std::make_unique<Impl>())
    {
    }

    Certificate::~Certificate() = default;

    bool Certificate::read(const std::string& text)
    {
        mpImpl = std::make_unique<Impl>();
        mbedtls_x509_crt& parsed = mpImpl->parsed;
        const unsigned char* pText = (const unsigned char*)text.c_str();
        if (text.empty() || mbedtls_x509_crt_parse(&parsed, pText, text.size() + 1) != 0 || !isRightKind(parsed.pk))
        {
            mpImpl = std::make_unique<Impl>();
            return false;
        }
        CORE_ASSERT(!getBytes().empty());
        return CORE_ASSERT(!getSignature().empty());
    }

    ByteView Certificate::getBytes() const
    {
        return { mpImpl->parsed.raw.p, mpImpl->parsed.raw.len };
    }

    ByteView Certificate::getSignature() const
    {
        const mbedtls_x509_buf& signature = mpImpl->parsed.MBEDTLS_PRIVATE(sig);
        return { signature.p, signature.len };
    }

    bool Certificate::hasSigned(ByteView message, ByteView signature) const
    {
        if (getBytes().empty())
        {
            return false;
        }
        const Bytes sum = hash({ message });
        CORE_ASSERT(sum.size() == HASH_SIZE);
        return mbedtls_pk_verify(&mpImpl->parsed.pk, MBEDTLS_MD_SHA256, sum.data(), sum.size(), signature.data(), signature.size()) == 0;
    }

    Identity::Impl::Impl()
    {
        mbedtls_entropy_init(&entropy);
        mbedtls_ctr_drbg_init(&random);
        mbedtls_pk_init(&key);
        mbedtls_x509_crt_init(&own);
        hasRandom = mbedtls_ctr_drbg_seed(&random, mbedtls_entropy_func, &entropy, nullptr, 0) == 0;
    }

    Identity::Impl::~Impl()
    {
        mbedtls_x509_crt_free(&own);
        mbedtls_pk_free(&key);
        mbedtls_ctr_drbg_free(&random);
        mbedtls_entropy_free(&entropy);
    }

    Identity::Identity() : mpImpl(std::make_unique<Impl>())
    {
    }

    Identity::~Identity() = default;

    bool Identity::make()
    {
        mpImpl = std::make_unique<Impl>();
        Impl& impl = *mpImpl;
        std::array<unsigned char, MOST_TEXT> text{};
        bool isDone = impl.hasRandom && mbedtls_pk_setup(&impl.key, mbedtls_pk_info_from_type(MBEDTLS_PK_RSA)) == 0;
        isDone = isDone && mbedtls_rsa_gen_key(mbedtls_pk_rsa(impl.key), mbedtls_ctr_drbg_random, &impl.random, KEY_BITS, 65537) == 0;
        isDone = isDone && mbedtls_pk_write_key_pem(&impl.key, text.data(), text.size()) == 0;
        if (!CORE_ASSERT(isDone))
        {
            return false;
        }
        CORE_ASSERT(isRightKind(impl.key));
        const std::string certificate = writeCertificate(impl.key, impl.random);
        return CORE_ASSERT(!certificate.empty()) && read(certificate, (const char*)text.data());
    }

    bool Identity::read(const std::string& certificate, const std::string& key)
    {
        mpImpl = std::make_unique<Impl>();
        Impl& impl = *mpImpl;
        const unsigned char* pCertificate = (const unsigned char*)certificate.c_str();
        const unsigned char* pKey = (const unsigned char*)key.c_str();
        bool isRight = impl.hasRandom && !key.empty() && impl.certificate.read(certificate);
        isRight = isRight && mbedtls_x509_crt_parse(&impl.own, pCertificate, certificate.size() + 1) == 0;
        isRight = isRight && mbedtls_x509_crt_has_ext_type(&impl.own, MBEDTLS_X509_EXT_BASIC_CONSTRAINTS) != 0; // Ours didn't at first
        isRight = isRight && mbedtls_pk_parse_key(&impl.key, pKey, key.size() + 1, nullptr, 0, mbedtls_ctr_drbg_random, &impl.random) == 0;
        isRight = isRight && isRightKind(impl.key) && mbedtls_pk_check_pair(&impl.own.pk, &impl.key, mbedtls_ctr_drbg_random, &impl.random) == 0;
        if (!isRight)
        {
            mpImpl = std::make_unique<Impl>();
            return false;
        }
        impl.certificateText = certificate;
        impl.keyText = key;
        impl.isReady = true;
        CORE_ASSERT(getSignature().size() == SIGNATURE_SIZE);
        return CORE_ASSERT(isReady());
    }

    bool Identity::isReady() const
    {
        return mpImpl->isReady;
    }

    const std::string& Identity::getCertificate() const
    {
        return mpImpl->certificateText;
    }

    const std::string& Identity::getKey() const
    {
        return mpImpl->keyText;
    }

    ByteView Identity::getSignature() const
    {
        return mpImpl->certificate.getSignature();
    }

    Bytes Identity::sign(ByteView message)
    {
        Impl& impl = *mpImpl;
        if (!CORE_ASSERT(impl.isReady))
        {
            return {};
        }
        const Bytes sum = hash({ message });
        Bytes signature(MBEDTLS_PK_SIGNATURE_MAX_SIZE);
        std::size_t size = 0;
        const int result = mbedtls_pk_sign(&impl.key, MBEDTLS_MD_SHA256, sum.data(), sum.size(), signature.data(), signature.size(), &size, mbedtls_ctr_drbg_random, &impl.random);
        signature.resize(result == 0 ? size : 0);
        CORE_ASSERT(signature.size() == SIGNATURE_SIZE);
        return signature;
    }

    Bytes Identity::makeSecret(std::size_t size)
    {
        Bytes secret(size);
        CORE_ASSERT(size > 0 && size <= MBEDTLS_CTR_DRBG_MAX_REQUEST);
        const bool isDone = mpImpl->hasRandom && mbedtls_ctr_drbg_random(&mpImpl->random, secret.data(), size) == 0;
        CORE_ASSERT(isDone);
        return isDone ? secret : Bytes();
    }
}
