/*
 * frame_former.h
 */

#ifndef INC_FRAME_FORMER_H_
#define INC_FRAME_FORMER_H_

#include <stdint.h>
#include "cmd.h"
#include "hmac.h"
#include "link_config.h"

#define FRAME_PREAMBLE_0    0xAAU
#define FRAME_PREAMBLE_1    0x55U
#define FRAME_PREAMBLE_2    0xAAU
#define FRAME_PREAMBLE_3    0x55U
#define FRAME_PREAMBLE_LEN  2

#define FRAME_SEQ_LEN       4

/* ================= PAYLOAD ================= */
/* Nowa struktura wewnętrzna (przed Hammingiem) = 24B */
#define FRAME_PAYLOAD_LEN   6    /* Tylko TC (1B) + TIME (4B) + RPT (1B) */
#define FRAME_FEC_INNER_LEN 24   /* Łącznie: SEQ(2B) + DATA(6B) + CRC(4B) + HMAC(12B) */
#define FRAME_HAMMING_LEN   48   /* 24B * 2 po kodowaniu Hamminga (8,4) */

/* ================= SECURITY ================= */
#define FRAME_HMAC_LEN      12    /* HMAC-SHA256-96 (12B) */

/* ================= FRAME OFFSETS ================= */
#define FRAME_OFF_PREAMBLE  0
#define FRAME_OFF_SEQ       (FRAME_OFF_PREAMBLE + FRAME_PREAMBLE_LEN)
#define FRAME_OFF_HAMMING   (FRAME_OFF_SEQ      + FRAME_SEQ_LEN)
#define FRAME_OFF_HMAC      (FRAME_OFF_HAMMING  + FRAME_HAMMING_LEN)

#define FRAME_TOTAL_LEN     50

typedef struct {
    uint8_t buf[FRAME_TOTAL_LEN];
} frame_former_t;

typedef struct {
    uint8_t *buf;
    uint16_t len;
} frame_former_ret_t;

void frame_former_init(frame_former_t *ff);
frame_former_ret_t frame_former_next(frame_former_t *ff, const telecommand_t *tc);

#endif /* INC_FRAME_FORMER_H_ */
