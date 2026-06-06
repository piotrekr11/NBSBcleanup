/*
 * demo_sequence.h
 */

#ifndef INC_DEMO_SEQUENCE_H_
#define INC_DEMO_SEQUENCE_H_

#include <stdint.h>
#include "cmd.h"

#define DEMO_SEQ_LEN 100

typedef struct {
    uint8_t  TC;       /* kod telekomendy */
    uint32_t TIME;     /* spakowane pole TIME (flaga + WN + TOW) */
    uint8_t  rpt_tot;  /* liczba powtórzeń (1 = brak powtarzania) */
} demo_entry_t;

extern const demo_entry_t demo_sequence[DEMO_SEQ_LEN];

/* Buduje telecommand_t z wpisu demo i ustawia RPT_IDX na podany idx (0-based).
 * SEQ jest dodawany później podczas formowania ramki. */
telecommand_t demo_entry_to_tc(const demo_entry_t *entry, uint8_t rpt_idx);

#endif /* INC_DEMO_SEQUENCE_H_ */
