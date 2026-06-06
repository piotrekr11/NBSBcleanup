from Crypto.Cipher import AES
import hmac as hmac_lib
import hashlib

KEY = bytes([
    0x2B, 0x7E, 0x15, 0x16, 0x28, 0xAE, 0xD2, 0xA6,
    0xAB, 0xF7, 0x15, 0x88, 0x09, 0xCF, 0x4F, 0x3C
])

PREAMBLE       = bytes([0xAA, 0x55])
FRAME_TOTAL_LEN = 50
FRAME_HMAC_LEN  = 12  # z outputów C

# ── Hamming(8,4) ──────────────────────────────────────────────────────────────
def encode_nibble(nibble):
    d0=(nibble>>0)&1; d1=(nibble>>1)&1
    d2=(nibble>>2)&1; d3=(nibble>>3)&1
    p1=d3^d2^d0; p2=d3^d1^d0; p4=d2^d1^d0
    cw7=(p1<<6)|(p2<<5)|(d3<<4)|(p4<<3)|(d2<<2)|(d1<<1)|d0
    p8=p1^p2^d3^p4^d2^d1^d0
    return (p8<<7)|cw7

def hamming_encode(data: bytes) -> bytes:
    out = []
    for b in data:
        out.append(encode_nibble((b>>4)&0x0F))
        out.append(encode_nibble( b    &0x0F))
    return bytes(out)

# ── AES-CTR — jeden ciągły strumień (jak CMOX bez resetu) ────────────────────
_aes_cipher = None

def aes_reset():
    global _aes_cipher
    iv = bytearray(16)  # nonce = 0, counter = 0
    _aes_cipher = AES.new(KEY, AES.MODE_CTR,
                          nonce=bytes(iv[:8]),
                          initial_value=b'\x00'*8)

def aes_ctr_encrypt(data: bytes, seq: int) -> bytes:
    iv = bytearray(16)
    iv[6] = (seq >> 8) & 0xFF
    iv[7] =  seq       & 0xFF
    # CMOX traktuje cale 16B IV jako licznik big-endian
    initial_value = int.from_bytes(iv, 'big')
    cipher = AES.new(KEY, AES.MODE_CTR,
                     nonce=b'',
                     initial_value=initial_value)
    return cipher.encrypt(data)

# ── HMAC-SHA256 truncated ─────────────────────────────────────────────────────
def hmac_compute(data: bytes) -> bytes:
    return hmac_lib.new(KEY, data, hashlib.sha256).digest()[:FRAME_HMAC_LEN]

# ── CRC-32 STM32 ──────────────────────────────────────────────────────────────
def crc32_stm32(data: bytes) -> int:
    crc = 0xFFFFFFFF
    for byte in data:
        crc ^= byte << 24
        for _ in range(8):
            if crc & 0x80000000:
                crc = ((crc<<1)^0x04C11DB7)&0xFFFFFFFF
            else:
                crc = (crc<<1)&0xFFFFFFFF
    return crc

def fmt(data: bytes) -> str:
    return ' '.join(f'{b:02X}' for b in data)

# ── budowanie ramki ───────────────────────────────────────────────────────────
def build_and_print_frame(seq: int, payload: bytes):
    cipher = aes_ctr_encrypt(payload, seq)
    hamming   = hamming_encode(cipher)
    seq_bytes = bytes([(seq>>8)&0xFF, seq&0xFF])
    hmac_bytes = hmac_compute(seq_bytes + hamming)

    frame = bytearray(FRAME_TOTAL_LEN)
    frame[0:2]  = PREAMBLE
    frame[2:4]  = seq_bytes
    frame[4:16] = hamming
    frame[16:16+FRAME_HMAC_LEN] = hmac_bytes

    crc_end = 16 + FRAME_HMAC_LEN
    crc = crc32_stm32(bytes(frame[:crc_end]))
    frame[crc_end+0] = (crc>>24)&0xFF
    frame[crc_end+1] = (crc>>16)&0xFF
    frame[crc_end+2] = (crc>> 8)&0xFF
    frame[crc_end+3] =  crc     &0xFF

    print("----- FRAME DEBUG -----")
    print(f"SEQ=0x{seq:08X}")
    print(f"PAYLOAD: {fmt(payload)} ")
    print(f"CIPHER: {fmt(cipher)} ")
    print(f"HAMMING: {fmt(hamming)} ")
    print(f"HMAC: {fmt(hmac_bytes)} ")
    print(f"CRC=0x{crc:08X}")
    print(f"FRAME: {fmt(frame)} ")
    print("-----------------------")

# ── demo sequence ─────────────────────────────────────────────────────────────
demo_sequence = [
    (0x01, 0x00000000, 0x01),  # TC_RESET
    (0x02, 0x00000000, 0x01),  # TC_PAYLOAD_ON
    (0x07, 0x00000000, 0x01),  # TC_ENABLE_GNSS
    (0x04, 0x00000000, 0x01),  # TC_BEGIN_ACQUISITION
    (0x09, 0x00000000, 0x01),  # TC_CAPTURE_IMAGE
    (0x06, 0x00000000, 0x01),  # TC_DOWNLINK_DATA
    (0x05, 0x00000000, 0x01),  # TC_STOP_ACQUISITION
    (0x03, 0x00000000, 0x01),  # TC_PAYLOAD_OFF
    (0x08, 0x00000000, 0x01),  # TC_DISABLE_GNSS
    (0x0A, 0x00000000, 0x01),  # TC_DELETE_IMAGE
]

aes_reset()  # inicjalizacja strumienia AES przed pętlą

seq = 0
for (tc, time_val, rpt) in demo_sequence:
    seq += 1
    payload = bytes([
        tc,
        (time_val>>24)&0xFF,
        (time_val>>16)&0xFF,
        (time_val>> 8)&0xFF,
         time_val     &0xFF,
        rpt
    ])
    build_and_print_frame(seq, payload)