/*
 * crc.h
 */

#ifndef CRC_H
#define CRC_H

#include <stdint.h>

uint32_t crc32_hw(const uint8_t *data, uint16_t len);

#endif
