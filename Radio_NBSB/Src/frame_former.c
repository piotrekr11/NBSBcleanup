/*
 * frame_former.c
 */

#include "frame_former.h"
#include "hamming.h"
#include "seq.h"
#include "crypto.h"
#include "hmac.h"
#include "cout.h"
#include <main.h>
#include <string.h>
#include "interleaver.h"
#include <stdio.h>
#include "link_config.h"

static void serialize_payload(const telecommand_t *tc, uint8_t *out)
{
    out[0]  = tc->TC;
    out[1]  = (tc->TIME >> 24) & 0xFF;
    out[2]  = (tc->TIME >> 16) & 0xFF;
    out[3]  = (tc->TIME >>  8) & 0xFF;
    out[4]  =  tc->TIME        & 0xFF;
    out[5]  = tc->RPT;
}

static uint32_t crc32_hw(const uint8_t *data, uint16_t len)
{
    RCC->AHB1ENR |= RCC_AHB1ENR_CRCEN;
    CRC->CR = CRC_CR_RESET;
    for (uint16_t i = 0; i < len; i++) {
        ((volatile uint8_t *)(&CRC->DR))[0] = data[i];
    }
    uint32_t crc_val = CRC->DR;
    CRC->CR = CRC_CR_RESET;
    return crc_val;
}

void frame_former_init(frame_former_t *ff)
{
    if (ff == NULL) return;
    memset(ff->buf, 0, FRAME_TOTAL_LEN);
}

static void frame_former_print_frame(const uint8_t *inner_block, const uint8_t *frame)
{
    print_s_lf("--- [TX NEW FRAME GENERATED] ---");
    print_s_lf("1. Inner Block (24B before Hamming):");

    char hex_line[128];
    int pos = 0;

    pos = snprintf(hex_line, sizeof(hex_line), "  [SEQ] %02X %02X  [DATA] ", inner_block[0], inner_block[1]);

    for (int i = 2; i < 8; i++) {
        pos += snprintf(&hex_line[pos], sizeof(hex_line) - pos, "%02X ", inner_block[i]);
    }

    pos += snprintf(&hex_line[pos], sizeof(hex_line) - pos, " [CRC] ");

    for (int i = 8; i < 12; i++) {
        pos += snprintf(&hex_line[pos], sizeof(hex_line) - pos, "%02X ", inner_block[i]);
    }

    pos += snprintf(&hex_line[pos], sizeof(hex_line) - pos, " [HMAC] ");

    for (int i = 12; i < 24; i++) {
        pos += snprintf(&hex_line[pos], sizeof(hex_line) - pos, "%02X ", inner_block[i]);
    }

    print_s_lf(hex_line);
    print_s_lf("2. Physical RF Frame (50B over the air):");

    for (int row = 0; row < 2; row++) {
        pos = 0;
        pos += snprintf(hex_line, sizeof(hex_line), "  ");

        for (int i = 0; i < 25; i++) {
            int idx = row * 25 + i;
            pos += snprintf(&hex_line[pos], sizeof(hex_line) - pos, "%02X ", frame[idx]);
        }
        print_s_lf(hex_line);
    }
    print_s_lf("---------------------------------");
}

frame_former_ret_t frame_former_next(frame_former_t *ff, const telecommand_t *tc)
{
    frame_former_ret_t ret = {NULL, 0};
    if (ff == NULL || tc == NULL) return ret;

    memset(ff->buf, 0, FRAME_TOTAL_LEN);
    uint8_t *frame = ff->buf;

    /* 1. Niekodowana preambuła aplikacji (2B) */
    frame[0] = 0xAA;
    frame[1] = 0x55;

    /* 2. Przygotowanie bloku wewnętrznego (24B) */
    uint8_t inner_block[24];
    memset(inner_block, 0, 24);

    // a) SEQ (2B) -> indeksy 0-1
    uint32_t seq32 = seq_next();
    uint16_t seq16 = (uint16_t)(seq32 & 0xFFFF);

    inner_block[0] = (seq16 >> 8) & 0xFF;
    inner_block[1] =  seq16       & 0xFF;

    // b) Szyfrowanie lub surowy payload -> indeksy 2-7
    uint8_t payload[FRAME_PAYLOAD_LEN];
    serialize_payload(tc, payload);

#if ENABLE_ENCRYPT
    if (crypto_encrypt(payload, &inner_block[2], FRAME_PAYLOAD_LEN, seq16) != 0) return ret;
#else
    memcpy(&inner_block[2], payload, FRAME_PAYLOAD_LEN); // Kopia tekstu jawnego
#endif

    // c) Suma kontrolna CRC32 -> indeksy 8-11
#if ENABLE_CRC
    uint32_t crc = crc32_hw(&inner_block[2], FRAME_PAYLOAD_LEN);
    inner_block[8]  = (crc >> 24) & 0xFF;
    inner_block[9]  = (crc >> 16) & 0xFF;
    inner_block[10] = (crc >>  8) & 0xFF;
    inner_block[11] =  crc        & 0xFF;
#else
    memset(&inner_block[8], 0, 4); // Wstrzykiwanie pustych zer
#endif

    // d) Autentykacja HMAC -> indeksy 12-23 (ograniczony HMAC z 16 out do 12!)
#if ENABLE_HMAC
    uint8_t full_mac[HMAC_OUT_LEN];
    if (hmac_compute(inner_block, 12, full_mac) != 0) return ret;
    memcpy(&inner_block[12], full_mac, 12);
#else
    memset(&inner_block[12], 0, 12); // Wstrzykiwanie pustych zer
#endif

    /* 3. Kodowanie Hamminga na CAŁOŚĆ bloku wewnętrznego (24B -> 48B) */
#if ENABLE_HAMMING
    hamming_encode_block(inner_block, 24, &frame[2]);
#else
    // Dummy Hamming: mapujemy bajty 1:1, rozszerzając 24B do 48B bez parzystości.
    // Każdy bajt rozbijamy na dwa bajty (nybble), symulując strukturę wyjściową Hamminga.
    for (int i = 0; i < 24; i++) {
        frame[2 + (2 * i)]     = (inner_block[i] >> 4) & 0x0F;
        frame[2 + (2 * i) + 1] = inner_block[i] & 0x0F;
    }
#endif

    /* 4. PRZEPLOT (Interleaving) CAŁEJ RAMKI (50B) */
#if ENABLE_INTERLEAVER
    uint8_t interleaved_frame[FRAME_TOTAL_LEN];
    interleaver_encode(frame, interleaved_frame);
    memcpy(frame, interleaved_frame, FRAME_TOTAL_LEN);
#else
    // Jeśli wyłączony, ramka w ff->buf zostaje w naturalnym, liniowym układzie bajtów
#endif

    ret.buf = frame;
    ret.len = FRAME_TOTAL_LEN;

    /* ===================================================================== */
    /* DIAGNOSTYKA TRANSMISJI (TX ONLY)                                      */
    /* ===================================================================== */
    frame_former_print_frame(inner_block, frame);

    return ret;
}
