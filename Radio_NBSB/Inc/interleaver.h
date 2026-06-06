/*
 * interleaver.h
 */

#ifndef INC_INTERLEAVER_H_
#define INC_INTERLEAVER_H_

#include <stdint.h>

#define INTERLEAVER_ROWS  8
#define INTERLEAVER_COLS  50
#define INTERLEAVER_BITS  (INTERLEAVER_ROWS * INTERLEAVER_COLS)  /* 400 = 50B */

void interleaver_encode(const uint8_t *in, uint8_t *out);
void interleaver_decode(const uint8_t *in, uint8_t *out);

#endif /* INC_INTERLEAVER_H_ */
