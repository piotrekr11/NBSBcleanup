/*
 * rpt.h
 */

#ifndef INC_RPT_H_
#define INC_RPT_H_

#include <stdint.h>

/* RPT bajt layout:
 * bits 7-4: RPT_IDX - numer aktualnej kopii (0-based)
 * bits 3-0: RPT_TOT - łączna liczba kopii N (1 = brak powtarzania)
 */

#define RPT_NO_REPEAT 0x01  /* RPT_IDX=0, RPT_TOT=1 -> pojedyncze wysłanie */

/* Pakuje RPT_IDX i RPT_TOT do jednego bajtu. */
uint8_t rpt_pack(uint8_t idx, uint8_t tot);

/* Rozpakowuje bajt RPT na RPT_IDX i RPT_TOT. */
void rpt_unpack(uint8_t rpt, uint8_t *idx, uint8_t *tot);

#endif /* INC_RPT_H_ */
