/*
 * hmac.c
 */

#include "hmac.h"
#include "crypto.h"
#include "cmox_crypto.h"
#include <string.h>
#include "cout.h"

/* HMAC liczone nad: SEQ(2B jawne) + zaszyfrowany blok Hamminga(12B)
 * Klucz ten sam co do szyfrowania - crypto_key */

int hmac_compute(const uint8_t *data, uint16_t data_len, uint8_t out[HMAC_OUT_LEN])
{
    uint8_t full_hmac[32];
    size_t out_len = 0;

    cmox_mac_retval_t retval = cmox_mac_compute(
        CMOX_HMAC_SHA256_ALGO,
        data,
        data_len,
        crypto_key,
        CRYPTO_KEY_LEN,
        NULL,
        0,
        full_hmac,
        sizeof(full_hmac),
        &out_len
    );

    if (retval != CMOX_MAC_SUCCESS)
        return -1;

    memcpy(out, full_hmac, HMAC_OUT_LEN);
    return 0;
}

int hmac_verify(const uint8_t *data, uint16_t data_len, const uint8_t expected[HMAC_OUT_LEN])
{
    uint8_t computed[HMAC_OUT_LEN];

    if (hmac_compute(data, data_len, computed) != 0)
        return -1;

    // Używamy gotowej, bezpiecznej funkcji z cout.h
    print_hex_buffer("COMPUTED HMAC", computed, HMAC_OUT_LEN);
    print_hex_buffer("EXPECTED HMAC", expected, HMAC_OUT_LEN);

    uint8_t diff = 0;
    for (uint8_t i = 0; i < HMAC_OUT_LEN; i++) {
        diff |= computed[i] ^ expected[i];
    }

    return (diff == 0) ? 0 : -1;
}
