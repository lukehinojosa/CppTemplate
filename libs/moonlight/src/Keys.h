#pragma once

#include <mbedtls/ctr_drbg.h>
#include <mbedtls/entropy.h>
#include <mbedtls/pk.h>
#include <mbedtls/x509_crt.h>

#include "moonlight/Identity.h"

// What's inside those two, for whatever in here talks to Mbed TLS itself
namespace moonlight
{
    struct Certificate::Impl
    {
        Impl() { mbedtls_x509_crt_init(&parsed); }
        ~Impl() { mbedtls_x509_crt_free(&parsed); }
        Impl(const Impl&) = delete;
        Impl& operator=(const Impl&) = delete;

        mbedtls_x509_crt parsed{};
    };

    struct Identity::Impl
    {
        Impl();
        ~Impl();
        Impl(const Impl&) = delete;
        Impl& operator=(const Impl&) = delete;

        mbedtls_entropy_context entropy{};
        mbedtls_ctr_drbg_context random{};
        mbedtls_pk_context key{};
        Certificate certificate;
        mbedtls_x509_crt own{}; // The same certificate, to show to others
        std::string certificateText;
        std::string keyText;
        bool hasRandom = false;
        bool isReady = false;
    };
}
