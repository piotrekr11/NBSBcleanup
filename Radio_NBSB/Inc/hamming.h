/*
 * hamming.h
 */

#ifndef INC_HAMMING_H_
#define INC_HAMMING_H_

#include <stdint.h>

/*
 * Hamming(8,4) – rozszerzony systematyczny kod blokowy
 *
 * Każdy półbajt (4 bity danych d3..d0) jest kodowany do jednego
 * 8-bitowego słowa kodowego:
 *
 *   p1 = d3 ^ d2 ^ d0
 *   p2 = d3 ^ d1 ^ d0
 *   p4 = d2 ^ d1 ^ d0
 *   p8 = p1 ^ p2 ^ d3 ^ p4 ^ d2 ^ d1 ^ d0   (parzystość całkowita – bit rozszerzający)
 *
 *   bity słowa kodowego [7..0]: p8 p1 p2 d3 p4 d2 d1 d0
 *
 * Właściwości:
 *   - błędy 1-bitowe: możliwe do skorygowania,
 *   - błędy 2-bitowe: wykrywalne (bez możliwości korekcji),
 *   - każdy półbajt jest mapowany dokładnie na 1 bajt,
 *     dzięki czemu nie jest wymagane upakowywanie strumienia bitów.
 *
 * hamming_encode_block:
 *   in      - wskaźnik na dane wejściowe,
 *   in_len  - liczba bajtów wejściowych,
 *   out     - bufor wyjściowy, musi pomieścić co najmniej in_len * 2 bajtów,
 *   zwraca  - liczbę zapisanych bajtów (zawsze in_len * 2).
 *
 * hamming_decode_block:
 *   in      - wskaźnik na zakodowane dane,
 *   in_len  - liczba zakodowanych bajtów (musi być parzysta),
 *   out     - bufor wyjściowy, musi pomieścić co najmniej in_len / 2 bajtów,
 *   zwraca  - liczbę zapisanych bajtów (zawsze in_len / 2),
 *             UWAGA: zwraca 0, jeśli in_len jest nieparzyste
 *             (nieprawidłowe dane wejściowe).
 */

uint8_t hamming_encode_block(const uint8_t *in, uint8_t in_len, uint8_t *out);
uint8_t hamming_decode_block(const uint8_t *in, uint8_t in_len, uint8_t *out);

#endif /* INC_HAMMING_H_ */
