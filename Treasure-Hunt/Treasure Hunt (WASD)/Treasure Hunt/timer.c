#include "timer.h"
#include <avr/io.h>
#include <avr/interrupt.h>

static volatile uint8_t remainingTime = 0;

void initTimer(void)
{
    remainingTime = 0;
    TCCR1A = 0;
    TCCR1B = 0;
    TCNT1 = 0;

    TIMSK1 &= ~(1 << TOIE1);
    TIFR1 = (1 << TOV1);
}

void startTimer(uint8_t seconds)
{
    stopTimer();
    remainingTime = seconds;

    // 16 MHz / 1024 = 15625 counts per second.
    TCNT1 = 49911;
    TIFR1 = (1 << TOV1);

    if (seconds > 0)
    {
        TIMSK1 |= (1 << TOIE1);
        TCCR1B = (1 << CS12) | (1 << CS10);
    }
}

void stopTimer(void)
{
    TIMSK1 &= ~(1 << TOIE1);
    TCCR1B = 0;
    TIFR1 = (1 << TOV1);
}

uint8_t getRemainingTime(void)
{
    return remainingTime;
}

ISR(TIMER1_OVF_vect)
{
    TCNT1 = 49911;

    if (remainingTime > 0)
        remainingTime--;

    if (remainingTime == 0)
        stopTimer();
}
