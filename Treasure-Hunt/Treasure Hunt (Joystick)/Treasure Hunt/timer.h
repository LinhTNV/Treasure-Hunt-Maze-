#ifndef TIMER_H
#define TIMER_H

#include <stdint.h>

void initTimer(void);
void startTimer(uint8_t seconds);
void stopTimer(void);
uint8_t getRemainingTime(void);

#endif
