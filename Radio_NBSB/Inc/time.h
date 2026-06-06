/*
 * time.h
 */

#ifndef INC_TIME_H_
#define INC_TIME_H_

#include <stdint.h>

/* Pole TIME bit layout:
 * bit 31:     IMMEDIATE(0) / SCHEDULED(1)
 * bit 30:     reserved
 * bits 29-20: WN  - GPS week number (10 bits, 0–1023)
 * bits 19-0:  TOW – time of week in seconds (20 bits, 0–604799)
 */

#define TIME_FLAG_IMMEDIATE  0U
#define TIME_FLAG_SCHEDULED  1U

typedef struct {
    uint16_t WN;   /* GPS week number */
    uint32_t TOW;  /* time of week, seconds */
} gps_time_t;


/* Pobiera aktualny czas GPS z systemu/odbiornika GNSS.
 * Zwraca 0 przy sukcesie, -1 przy błędzie. */
int gps_time_get(gps_time_t *out);

/* Pakuje flagę + WN + TOW do 32-bitowego słowa TIME.
 * flag: TIME_FLAG_IMMEDIATE lub TIME_FLAG_SCHEDULED */
uint32_t time_pack(uint8_t flag, uint16_t WN, uint32_t TOW);

/* Rozpakowuje 32-bitowe słowo TIME na składowe.
 * Zwraca flagę (0 lub 1), zapisuje WN i TOW przez wskaźniki. */
uint8_t time_unpack(uint32_t time_field, uint16_t *WN, uint32_t *TOW);

#endif /* INC_TIME_H_ */
