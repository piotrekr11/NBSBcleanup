/*
 * hamming.c
 */

#include "hamming.h"

/*
 * Kodowanie jednego półbajtu do słowa Hamming(8,4).
 *
 * Bit layout outputu [7..0]: p8 p1 p2 d3 p4 d2 d1 d0
 *
 *   p1 = d3 ^ d2 ^ d0
 *   p2 = d3 ^ d1 ^ d0
 *   p4 = d2 ^ d1 ^ d0
 *   p8 = parity of the 7-bit codeword (extended Hamming bit)
 */
static uint8_t encode_nibble(uint8_t nibble)
{
	/* Wyodrębnienie bitów danych */
    uint8_t d0 = (nibble >> 0) & 1;
    uint8_t d1 = (nibble >> 1) & 1;
    uint8_t d2 = (nibble >> 2) & 1;
    uint8_t d3 = (nibble >> 3) & 1;

    /* Obliczenie bitów parzystości */
    uint8_t p1 = d3 ^ d2 ^ d0;
    uint8_t p2 = d3 ^ d1 ^ d0;
    uint8_t p4 = d2 ^ d1 ^ d0;

    /* 7-bitowe słowo kodowe */
    uint8_t cw7 = (p1 << 6) | (p2 << 5) | (d3 << 4)
                | (p4 << 3) | (d2 << 2) | (d1 << 1) | d0;

    /* Globalny bit parzystości */
    uint8_t p8 = p1 ^ p2 ^ d3 ^ p4 ^ d2 ^ d1 ^ d0;

    return (uint8_t)((p8 << 7) | cw7);
}

/*
 * Dekodowanie jednego słowa Hamming(8,4).
 *
 * Syndrom wskazuje pozycję pojedynczego błędu,
 * który jest automatycznie korygowany.
 */
static uint8_t decode_nibble(uint8_t codeword)
{
    /* Pominięcie bitu p8 */
    uint8_t cw7 = codeword & 0x7F;

    uint8_t p1 = (cw7 >> 6) & 1;
    uint8_t p2 = (cw7 >> 5) & 1;
    uint8_t d3 = (cw7 >> 4) & 1;
    uint8_t p4 = (cw7 >> 3) & 1;
    uint8_t d2 = (cw7 >> 2) & 1;
    uint8_t d1 = (cw7 >> 1) & 1;
    uint8_t d0 = (cw7 >> 0) & 1;

    /* Obliczenie syndromu */
    uint8_t s1 = p1 ^ d3 ^ d2 ^ d0;
    uint8_t s2 = p2 ^ d3 ^ d1 ^ d0;
    uint8_t s4 = p4 ^ d2 ^ d1 ^ d0;

    uint8_t syndrome = (s4 << 2) | (s2 << 1) | s1;

    /* Korekcja pojedynczego błędu */
    if (syndrome != 0) {
        cw7 ^= (uint8_t)(1u << (7 - syndrome));

        d3 = (cw7 >> 4) & 1;
        d2 = (cw7 >> 2) & 1;
        d1 = (cw7 >> 1) & 1;
        d0 = (cw7 >> 0) & 1;
    }

    return (uint8_t)((d3 << 3) | (d2 << 2) | (d1 << 1) | d0);
}

/*
 * Kodowanie bloku danych.
 *
 * Każdy bajt wejściowy jest zamieniany na dwa
 * słowa Hamming(8,4). Zwraca liczbę zapisanych bajtów.
 */
uint8_t hamming_encode_block(const uint8_t *in, uint8_t in_len, uint8_t *out)
{
    uint8_t out_idx = 0;

    for (uint8_t i = 0; i < in_len; i++) {
        out[out_idx++] = encode_nibble((in[i] >> 4) & 0x0F);  /* high nibble */
        out[out_idx++] = encode_nibble( in[i]        & 0x0F); /* low nibble  */
    }

    return out_idx;
}

/*
 * Dekodowanie bloku danych.
 *
 * Każde dwa słowa Hamming(8,4) są odtwarzane
 * do jednego bajtu danych. Zwraca 0 dla
 * nieparzystej długości wejścia.
 */
uint8_t hamming_decode_block(const uint8_t *in, uint8_t in_len, uint8_t *out)
{
    if (in_len & 1) return 0;   /* must be even */

    uint8_t out_idx = 0;

    for (uint8_t i = 0; i < in_len; i += 2) {
        uint8_t high = decode_nibble(in[i]);
        uint8_t low  = decode_nibble(in[i + 1]);
        out[out_idx++] = (uint8_t)((high << 4) | low);
    }

    return out_idx;
}
