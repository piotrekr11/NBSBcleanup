/*
 * crc.c
 */

#include "crc.h"
#include "main.h"

uint32_t crc32_hw(const uint8_t *data, uint16_t len)
{
    RCC->AHB1ENR |= RCC_AHB1ENR_CRCEN;
    CRC->CR = CRC_CR_RESET;

    for (uint16_t i = 0; i < len; i++) {
        ((volatile uint8_t *)&CRC->DR)[0] = data[i];
    }

    return CRC->DR;
}
