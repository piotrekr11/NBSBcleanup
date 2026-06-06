/*
 * hmac.h
 */

#ifndef INC_HMAC_H_
#define INC_HMAC_H_

#include <stdint.h>

#define HMAC_OUT_LEN    16

/* Oblicza skrócony HMAC-SHA256-96 nad danymi.
 * Zwraca 0 przy sukcesie, -1 przy błędzie. */
int hmac_compute(const uint8_t *data, uint16_t data_len, uint8_t out[HMAC_OUT_LEN]);

/* Weryfikuje HMAC - porównanie stałoczasowe.
 * Zwraca 0 jeśli poprawny, -1 jeśli błędny lub błąd. */
int hmac_verify(const uint8_t *data, uint16_t data_len, const uint8_t expected[HMAC_OUT_LEN]);

#endif /* INC_HMAC_H_ */
