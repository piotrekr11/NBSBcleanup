/*
 * crypto.h
 */

#ifndef INC_CRYPTO_H_
#define INC_CRYPTO_H_

#include <stdint.h>

#define CRYPTO_KEY_LEN   16   /* AES-128 */
#define CRYPTO_IV_LEN    16   /* CTR: nonce(8B) + counter(8B zeroed) */

int crypto_init(void);

extern const uint8_t crypto_key[CRYPTO_KEY_LEN];

/* Szyfruje in_len bajtów AES-CTR, nonce budowany z SEQ.
 * Zwraca 0 przy sukcesie, -1 przy błędzie. */
int crypto_encrypt(const uint8_t *in, uint8_t *out, uint8_t in_len, uint32_t seq);

/* Deszyfruje - AES-CTR, encrypt == decrypt. */
int crypto_decrypt(const uint8_t *in, uint8_t *out, uint8_t in_len, uint32_t seq);

#endif /* INC_CRYPTO_H_ */
