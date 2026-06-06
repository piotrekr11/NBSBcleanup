/*
 * cmd.h
 */

#ifndef INC_CMD_H_
#define INC_CMD_H_

#include <stdint.h>

/* Definicje Telekomend */
#define TC_NOP               0x00
#define TC_RESET             0x01
#define TC_PAYLOAD_ON        0x02
#define TC_PAYLOAD_OFF       0x03
#define TC_BEGIN_ACQUISITION 0x04
#define TC_STOP_ACQUISITION  0x05
#define TC_DOWNLINK_DATA     0x06
#define TC_ENABLE_GNSS       0x07
#define TC_DISABLE_GNSS      0x08
#define TC_CAPTURE_IMAGE     0x09
#define TC_DELETE_IMAGE      0x0A

typedef struct {
    uint8_t  TC;            /* Kod telekomendy, 0x01–0xFF */
    uint32_t TIME;          /* Flaga czy wykonac teraz(1b) | residual(1b) | WN(10b) | TOW(20b) */
    uint8_t  RPT;           /* RPT_IDX(4b) | RPT_TOT(4b) */
} telecommand_t;

#endif /* INC_CMD_H_ */
