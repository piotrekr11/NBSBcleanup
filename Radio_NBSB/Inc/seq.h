/*
 * seq.h
 */

#ifndef INC_SEQ_H_
#define INC_SEQ_H_

#include <stdint.h>

/* Zwraca aktualną wartość licznika i inkrementuje go */
uint32_t seq_next(void);

/* Zwraca aktualną wartość licznika bez inkrementacji */
uint32_t seq_get(void);

/* Resetuje licznik do 0 */
void seq_reset(void);

/* Waliduje odebrany SEQ względem ostatniego zapamiętanego.
 * Zwraca 1 jeśli SEQ jest poprawny, 0 jeśli replay */
uint8_t seq_validate(uint32_t received_seq);

#endif /* INC_SEQ_H_ */
