/*
 * frame_parser.c
 */

#include "frame_parser.h"
#include "crypto.h"
#include "cout.h"
#include "hamming.h"
#include "hmac.h"
#include "rpt.h"
#include "seq.h"
#include "time.h"
#include <main.h>
#include <string.h>
#include "interleaver.h"
#include "link_config.h"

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

static void deserialize_payload(const uint8_t *payload, telecommand_t *tc)
{
    tc->TC = payload[0];
    tc->TIME = ((uint32_t)payload[1] << 24) |
               ((uint32_t)payload[2] << 16) |
               ((uint32_t)payload[3] <<  8) |
                (uint32_t)payload[4];
    tc->RPT = payload[5];
}

static void frame_parser_print_tc(const telecommand_t *tc, uint32_t seq)
{
    uint16_t wn;
    uint32_t tow;
    uint8_t time_flag = time_unpack(tc->TIME, &wn, &tow);

    uint8_t rpt_idx, rpt_tot;
    rpt_unpack(tc->RPT, &rpt_idx, &rpt_tot);

    print_s_lf("----- FRAME RX OK -----");
    print_sh_lf("SEQ=0x",      seq);
    print_sh_lf("CMD=0x",      tc->TC);
    print_su_lf("TIME_FLAG=",  time_flag);
    print_su_lf("WN=",         wn);
    print_su_lf("TOW=",        tow);
    print_su_lf("RPT_IDX=",    rpt_idx);
    print_su_lf("RPT_TOT=",    rpt_tot);
    print_s_lf("-----------------------");
}

void frame_parser_init(frame_parser_t *fp)
{
    if (fp == NULL) return;
    memset(fp, 0, sizeof(*fp));
}

void frame_parser_reset(frame_parser_t *fp)
{
    if (fp == NULL) return;
    memset(fp, 0, sizeof(*fp));
}

void frame_parser_parse(frame_parser_t *fp, const uint8_t *src, uint32_t len)
{
    if (fp == NULL || src == NULL || len != FRAME_TOTAL_LEN) return;

    /* Krok 0: Cofnięcie przeplotu dla CAŁOŚCI odebranych danych (50B) */
#if ENABLE_INTERLEAVER
    uint8_t deinterleaved_frame[FRAME_TOTAL_LEN];
    interleaver_decode(src, deinterleaved_frame);
    memcpy(fp->rx_buf, deinterleaved_frame, FRAME_TOTAL_LEN);
#else
    memcpy(fp->rx_buf, src, FRAME_TOTAL_LEN); // Bezpośrednie przepisanie liniowe
#endif

    /* Krok 1: Weryfikacja wysokopoziomowego ID aplikacji (0xAA, 0x55) */
    if ((fp->rx_buf[0] != 0xAA) || (fp->rx_buf[1] != 0x55)) return;

    /* Krok 2: Dekodowanie korekcyjne Hamminga (48B -> 24B) */
#if ENABLE_HAMMING
    uint8_t decoded_len = hamming_decode_block(&fp->rx_buf[2], 48, fp->inner_block);
    if (decoded_len != 24) return; // Zbyt wiele błędów w kanale
#else
    // Odwracamy Dummy Hamming Expansion (zwijamy dwa nybble z powrotem do 1 bajtu)
    for (int i = 0; i < 24; i++) {
        fp->inner_block[i] = ((fp->rx_buf[2 + (2 * i)] & 0x0F) << 4) |
                             (fp->rx_buf[2 + (2 * i) + 1] & 0x0F);
    }
#endif

    // Odczytujemy odzyskany licznik sekwencji SEQ
    uint16_t seq16 = ((uint16_t)fp->inner_block[0] << 8) | fp->inner_block[1];

    /* Krok 3: Kryptograficzna weryfikacja skróconego HMAC (12B) */
#if ENABLE_HMAC
    uint8_t computed_mac[16];
    if (hmac_compute(fp->inner_block, 12, computed_mac) != 0) return;

    if (memcmp(computed_mac, &fp->inner_block[12], 12) != 0)
    {
        print_s_lf("! SECURITY ALERT: HMAC MISMATCH!");
        return; // Detekcja manipulacji danymi lub złego klucza
    }
#else
    // Jeśli HMAC wyłączony, ignorujemy zawartość indeksów 12-23
#endif

    /* Krok 4: Weryfikacja sumy kontrolnej CRC32 */
#if ENABLE_CRC
    uint32_t rx_crc = ((uint32_t)fp->inner_block[8]  << 24) |
                      ((uint32_t)fp->inner_block[9]  << 16) |
                      ((uint32_t)fp->inner_block[10] <<  8) |
                       (uint32_t)fp->inner_block[11];

    uint32_t calc_crc = crc32_hw(&fp->inner_block[2], FRAME_PAYLOAD_LEN);
    if (calc_crc != rx_crc)
    {
        print_s_lf("! INTEGRITY ERROR: CRC32 MISMATCH!");
        return;
    }
#else
    (void)crc32_hw; // Unikamy ostrzeżenia kompilatora o nieużywanej funkcji
#endif

    /* Krok 5: Ochrona przed atakiem Replay */
    if (seq_validate((uint32_t)seq16) == 0)
    {
        print_s_lf("! REPLAY ATTACK DETECTED! Dropping packet.");
        return;
    }

    /* Krok 6: Deszyfrowanie payloadu (6 bajtów z indeksów 2-7) */
#if ENABLE_ENCRYPT
    if (crypto_decrypt(&fp->inner_block[2], fp->payload, FRAME_PAYLOAD_LEN, seq16) != 0) return;
#else
    memcpy(fp->payload, &fp->inner_block[2], FRAME_PAYLOAD_LEN); // Dane były jawne
#endif

    // Deserializacja i przekazanie danych do modułów wykonawczych obciążeń użytecznych
    telecommand_t tc;
    deserialize_payload(fp->payload, &tc);

    fp->last_tc = tc;
    fp->last_seq = (uint32_t)seq16;
    fp->has_last_tc = 1;
    fp->cnt++;

    frame_parser_print_tc(&tc, (uint32_t)seq16);
}
