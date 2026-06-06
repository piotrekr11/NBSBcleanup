/*
 * crypto.c
 */

#include "crypto.h"
#include "cmox_crypto.h"
#include <string.h>


int crypto_init(void)
{
    return (cmox_initialize(NULL) == CMOX_INIT_SUCCESS) ? 0 : -1;
}

const uint8_t crypto_key[CRYPTO_KEY_LEN] = {
    0x2B, 0x7E, 0x15, 0x16, 0x28, 0xAE, 0xD2, 0xA6,
    0xAB, 0xF7, 0x15, 0x88, 0x09, 0xCF, 0x4F, 0x3C
};

/* Buduje 16B IV dla AES-CTR z SEQ (uint32_t).
 * Starsze 8B = nonce (SEQ na pozycjach 4-7).
 * Młodsze 8B = counter zerowany. */
static void build_iv(uint32_t seq, uint8_t *iv)
{
    memset(iv, 0, CRYPTO_IV_LEN);
    iv[4] = (seq >> 24) & 0xFF;
    iv[5] = (seq >> 16) & 0xFF;
    iv[6] = (seq >>  8) & 0xFF;
    iv[7] =  seq        & 0xFF;
}

static int aes_ctr_process(const uint8_t *in, uint8_t *out,
                            uint8_t in_len, uint32_t seq)
{
    uint8_t iv[CRYPTO_IV_LEN];
    build_iv(seq, iv);

    size_t out_len = 0;
    cmox_cipher_retval_t retval = cmox_cipher_encrypt(
        CMOX_AESFAST_CTR_ENC_ALGO,
        in,         in_len,
        crypto_key, CRYPTO_KEY_LEN,
        iv,         CRYPTO_IV_LEN,
        out,        &out_len
    );

    if (retval != CMOX_CIPHER_SUCCESS)
        return -1;

    return 0;
}

int crypto_encrypt(const uint8_t *in, uint8_t *out, uint8_t in_len, uint32_t seq)
{
    return aes_ctr_process(in, out, in_len, seq);
}

int crypto_decrypt(const uint8_t *in, uint8_t *out, uint8_t in_len, uint32_t seq)
{
    return aes_ctr_process(in, out, in_len, seq);
}
