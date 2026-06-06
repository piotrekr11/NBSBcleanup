/*
 * time.c
 */

#include "time.h"

/* Pobiera aktualny czas GPS z systemu/odbiornika GNSS.
 * Zwraca 0 przy sukcesie, -1 przy błędzie. */
int gps_time_get(gps_time_t *out) {

	// Na ten moment mock-up
    out->WN  = 0;
    out->TOW = 0;

    return 0;
}


/* Pakuje flagę + WN + TOW do 32-bitowego słowa TIME.
 * flag: TIME_FLAG_IMMEDIATE lub TIME_FLAG_SCHEDULED */
uint32_t time_pack(uint8_t flag, uint16_t WN, uint32_t TOW) {

    uint32_t time_field = 0;

    time_field |= ((uint32_t)(flag & 0x1)   << 31);  /* bit 31: flaga */
    time_field |= ((uint32_t)(WN   & 0x3FF) << 20);  /* bity 29-20: WN */
    time_field |= ((uint32_t)(TOW  & 0xFFFFF));      /* bity 19-0: TOW */

    return time_field;
}

/* Rozpakowuje 32-bitowe słowo TIME na składowe.
 * Zwraca flagę (0 lub 1), zapisuje WN i TOW przez wskaźniki. */
uint8_t time_unpack(uint32_t time_field, uint16_t *WN, uint32_t *TOW) {
    *WN  = (uint16_t)((time_field >> 20) & 0x3FF);
    *TOW = (uint32_t)( time_field        & 0xFFFFF);

    uint8_t flag = (uint8_t)((time_field >> 31) & 0x1);
    return flag;
}
