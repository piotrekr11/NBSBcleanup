/*
 * rpt.c
 */

#include "rpt.h"

uint8_t rpt_pack(uint8_t idx, uint8_t tot) {
    return (uint8_t)(((idx & 0x0F) << 4) | (tot & 0x0F));
}

void rpt_unpack(uint8_t rpt, uint8_t *idx, uint8_t *tot) {
    *idx = (rpt >> 4) & 0x0F;
    *tot =  rpt       & 0x0F;
}
