/*
 * interleaver.c
 */

#include "interleaver.h"

/*
 * Bitowy interleaver blokowy 8x50 (400 bitów = 50 bajtów)
 *
 * Zapis:  wierszami  (bit po bicie, wiersz po wierszu)
 * Odczyt: kolumnami  (bit po bicie, kolumna po kolumnie)
 *
 * Burst 4 bitów z rzędu -> po de-interleave trafia do 4 różnych wierszy,
 * odległych od siebie o 50 pozycji -> Hamming widzi pojedyncze błędy.
 */

static inline uint8_t bit_get(const uint8_t *buf, int pos)
{
    return (buf[pos >> 3] >> (7 - (pos & 7))) & 1;
}

static inline void bit_set(uint8_t *buf, int pos, uint8_t val)
{
    if (val)
        buf[pos >> 3] |=  (1 << (7 - (pos & 7)));
    else
        buf[pos >> 3] &= ~(1 << (7 - (pos & 7)));
}

void interleaver_encode(const uint8_t *in, uint8_t *out)
{
    /* Zerowanie bufora wyjściowego */
    for (int i = 0; i < INTERLEAVER_ROWS * INTERLEAVER_COLS / 8; i++)
        out[i] = 0;

    for (int r = 0; r < INTERLEAVER_ROWS; r++)
        for (int c = 0; c < INTERLEAVER_COLS; c++)
            bit_set(out, c * INTERLEAVER_ROWS + r,
                    bit_get(in,  r * INTERLEAVER_COLS + c));
}

void interleaver_decode(const uint8_t *in, uint8_t *out)
{
    for (int i = 0; i < INTERLEAVER_ROWS * INTERLEAVER_COLS / 8; i++)
        out[i] = 0;

    for (int r = 0; r < INTERLEAVER_ROWS; r++)
        for (int c = 0; c < INTERLEAVER_COLS; c++)
            bit_set(out, r * INTERLEAVER_COLS + c,
                    bit_get(in,  c * INTERLEAVER_ROWS + r));
}
