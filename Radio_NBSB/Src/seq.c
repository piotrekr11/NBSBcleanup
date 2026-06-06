/*
 * seq.c
 */

#include "seq.h"

static uint32_t tx_counter  = 0;
static uint32_t last_rx_seq = 0;

uint32_t seq_next(void) {
    return ++tx_counter;
}

uint32_t seq_get(void) {
    return tx_counter;
}

void seq_reset(void) {
    tx_counter  = 0;
    last_rx_seq = 0;
}

uint8_t seq_validate(uint32_t received_seq) {
    if (received_seq <= last_rx_seq) {
        return 0;
    }
    last_rx_seq = received_seq;
    return 1;
}
