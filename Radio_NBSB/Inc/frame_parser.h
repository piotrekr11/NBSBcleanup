/*
 * frame_parser.h
 */

#ifndef INC_FRAME_PARSER_H_
#define INC_FRAME_PARSER_H_

#include <stdint.h>
#include "cmd.h"
#include "frame_former.h"
#include "link_config.h"

typedef struct {
    uint8_t rx_buf[FRAME_TOTAL_LEN];
    uint8_t hmac_input[FRAME_SEQ_LEN + FRAME_HAMMING_LEN];
    uint8_t inner_block[FRAME_FEC_INNER_LEN]; // Odzyskany blok 15B [Ciphertext + CRC]
    uint8_t payload[FRAME_PAYLOAD_LEN];

    telecommand_t last_tc;
    uint32_t      last_seq;
    uint8_t       has_last_tc;
    uint32_t      cnt;
} frame_parser_t;

void frame_parser_init(frame_parser_t *fp);
void frame_parser_reset(frame_parser_t *fp);
void frame_parser_parse(frame_parser_t *fp, const uint8_t *src, uint32_t len);

#endif /* INC_FRAME_PARSER_H_ */
