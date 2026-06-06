/*
 * demo_sequence.c
 */

#include "demo_sequence.h"
#include "seq.h"
#include "rpt.h"
#include <string.h>

telecommand_t demo_entry_to_tc(const demo_entry_t *entry, uint8_t rpt_idx)
{
    telecommand_t tc;
    memset(&tc, 0, sizeof(tc));
    tc.TC   = entry->TC;
    tc.TIME = entry->TIME;
    tc.RPT  = rpt_pack(rpt_idx, entry->rpt_tot);
    return tc;
}

const demo_entry_t demo_sequence[DEMO_SEQ_LEN] = {

    /* ---------- natychmiastowe, bez powtarzania ---------- */
    { TC_RESET,             0x00000000, 1 },
    { TC_PAYLOAD_ON,        0x00000000, 1 },
    { TC_ENABLE_GNSS,       0x00000000, 1 },
    { TC_BEGIN_ACQUISITION, 0x00000000, 1 },
    { TC_CAPTURE_IMAGE,     0x00000000, 1 },
    { TC_DOWNLINK_DATA,     0x00000000, 1 },
    { TC_STOP_ACQUISITION,  0x00000000, 1 },
    { TC_PAYLOAD_OFF,       0x00000000, 1 },
    { TC_DISABLE_GNSS,      0x00000000, 1 },
    { TC_DELETE_IMAGE,      0x00000000, 1 },

    /* ---------- zaplanowane (SCHEDULED, WN=100) ---------- */
    { TC_ENABLE_GNSS,       0x86400064, 1 },   /* TOW=100  */
    { TC_PAYLOAD_ON,        0x864001F4, 1 },   /* TOW=500  */
    { TC_BEGIN_ACQUISITION, 0x864003E8, 1 },   /* TOW=1000 */
    { TC_CAPTURE_IMAGE,     0x864007D0, 1 },   /* TOW=2000 */
    { TC_DOWNLINK_DATA,     0x86400BB8, 1 },   /* TOW=3000 */
    { TC_STOP_ACQUISITION,  0x86400FA0, 1 },   /* TOW=4000 */
    { TC_PAYLOAD_OFF,       0x864013E8, 1 },   /* TOW=5000 */
    { TC_DISABLE_GNSS,      0x864017D0, 1 },   /* TOW=6000 */
    { TC_DELETE_IMAGE,      0x86401BB8, 1 },   /* TOW=7000 */
    { TC_RESET,             0x86401FA0, 1 },   /* TOW=8000 */

    /* ---------- z powtarzaniem N=3 ---------- */
    { TC_RESET,             0x00000000, 3 },
    { TC_PAYLOAD_ON,        0x00000000, 3 },
    { TC_ENABLE_GNSS,       0x00000000, 3 },
    { TC_BEGIN_ACQUISITION, 0x00000000, 3 },
    { TC_CAPTURE_IMAGE,     0x00000000, 3 },
    { TC_DOWNLINK_DATA,     0x00000000, 3 },
    { TC_STOP_ACQUISITION,  0x00000000, 3 },
    { TC_PAYLOAD_OFF,       0x00000000, 3 },
    { TC_DISABLE_GNSS,      0x00000000, 3 },
    { TC_DELETE_IMAGE,      0x00000000, 3 },

    /* ---------- scheduled + powtarzanie N=2 ---------- */
    { TC_CAPTURE_IMAGE,     0x864007D0, 2 },
    { TC_DOWNLINK_DATA,     0x86400BB8, 2 },
    { TC_ENABLE_GNSS,       0x864003E8, 2 },
    { TC_PAYLOAD_ON,        0x864001F4, 2 },
    { TC_BEGIN_ACQUISITION, 0x86401388, 2 },

    /* ---------- dopełnienie do 100 ---------- */
    { TC_NOP,               0x00000000, 1 },
    { TC_PAYLOAD_ON,        0x00000000, 1 },
    { TC_PAYLOAD_OFF,       0x00000000, 1 },
    { TC_ENABLE_GNSS,       0x00000000, 1 },
    { TC_DISABLE_GNSS,      0x00000000, 1 },
    { TC_CAPTURE_IMAGE,     0x00000000, 1 },
    { TC_DOWNLINK_DATA,     0x00000000, 1 },
    { TC_DELETE_IMAGE,      0x00000000, 1 },
    { TC_BEGIN_ACQUISITION, 0x00000000, 1 },
    { TC_STOP_ACQUISITION,  0x00000000, 1 },
    { TC_RESET,             0x00000000, 1 },
    { TC_NOP,               0x00000000, 1 },
    { TC_PAYLOAD_ON,        0x00000000, 1 },
    { TC_ENABLE_GNSS,       0x00000000, 1 },
    { TC_CAPTURE_IMAGE,     0x00000000, 1 },
    { TC_DOWNLINK_DATA,     0x00000000, 1 },
    { TC_STOP_ACQUISITION,  0x00000000, 1 },
    { TC_PAYLOAD_OFF,       0x00000000, 1 },
    { TC_DISABLE_GNSS,      0x00000000, 1 },
    { TC_DELETE_IMAGE,      0x00000000, 1 },
    { TC_NOP,               0x00000000, 1 },
    { TC_RESET,             0x00000000, 1 },
    { TC_PAYLOAD_ON,        0x00000000, 1 },
    { TC_ENABLE_GNSS,       0x00000000, 1 },
    { TC_BEGIN_ACQUISITION, 0x00000000, 1 },
    { TC_CAPTURE_IMAGE,     0x00000000, 1 },
    { TC_DOWNLINK_DATA,     0x00000000, 1 },
    { TC_STOP_ACQUISITION,  0x00000000, 1 },
    { TC_PAYLOAD_OFF,       0x00000000, 1 },
    { TC_DISABLE_GNSS,      0x00000000, 1 },
    { TC_DELETE_IMAGE,      0x00000000, 1 },
    { TC_NOP,               0x00000000, 1 },
    { TC_RESET,             0x00000000, 1 },
    { TC_PAYLOAD_ON,        0x00000000, 1 },
    { TC_CAPTURE_IMAGE,     0x00000000, 1 },
    { TC_DOWNLINK_DATA,     0x00000000, 1 },
    { TC_ENABLE_GNSS,       0x00000000, 1 },
    { TC_BEGIN_ACQUISITION, 0x00000000, 1 },
    { TC_STOP_ACQUISITION,  0x00000000, 1 },
    { TC_PAYLOAD_OFF,       0x00000000, 1 },
    { TC_DISABLE_GNSS,      0x00000000, 1 },
    { TC_DELETE_IMAGE,      0x00000000, 1 },
    { TC_NOP,               0x00000000, 1 },
    { TC_RESET,             0x00000000, 1 },
    { TC_CAPTURE_IMAGE,     0x00000000, 1 },
    { TC_DOWNLINK_DATA,     0x00000000, 1 },
    { TC_PAYLOAD_ON,        0x00000000, 1 },
    { TC_ENABLE_GNSS,       0x00000000, 1 },
    { TC_BEGIN_ACQUISITION, 0x00000000, 1 },
    { TC_STOP_ACQUISITION,  0x00000000, 1 },
    { TC_PAYLOAD_OFF,       0x00000000, 1 },
    { TC_DISABLE_GNSS,      0x00000000, 1 },
    { TC_DELETE_IMAGE,      0x00000000, 1 },
    { TC_RESET,             0x00000000, 1 },
};
