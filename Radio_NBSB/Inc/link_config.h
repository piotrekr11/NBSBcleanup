/*
 * link_config.h
 *
 * Centralna konfiguracja modułowości stosu radiowego.
 * 1 = Warstwa włączona (Tryb Lotny / Produkcja)
 * 0 = Warstwa wyłączona (Tryb Laboratoryjny / Debug)
 */

#ifndef INC_LINK_CONFIG_H_
#define INC_LINK_CONFIG_H_

#define ENABLE_ENCRYPT      1  /* Szyfrowanie payloadu (AES) */
#define ENABLE_CRC          1  /* Suma kontrolna bloku danych (CRC32) */
#define ENABLE_HMAC         1  /* Autentyczność i integralność (HMAC-SHA256) */
#define ENABLE_HAMMING      1  /* Kodowanie korekcyjne FEC (Hamming 8,4) */
#define ENABLE_INTERLEAVER  1  /* Bitowy przeplot blokowy (Interleaver) */

/* Stałe wymiary ramki (niezmienne dla spójności HAL/Radia) */
#define FRAME_TOTAL_LEN     50
#define FRAME_PAYLOAD_LEN   6

#endif /* INC_LINK_CONFIG_H_ */
