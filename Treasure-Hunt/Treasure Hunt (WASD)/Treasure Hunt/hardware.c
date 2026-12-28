#ifndef F_CPU
#define F_CPU 16000000UL
#endif

#include <avr/io.h>
#include <util/delay.h>
#include "hardware.h"

#define LED_PORT PORTB
#define LED_DDR DDRB

#define BUZ_PORT PORTD
#define BUZ_DDR DDRD
#define BUZ_BIT 7

static void setLEDs(uint8_t mask)
{
	mask = ~mask; // LEDs are active-low.
	LED_PORT = (LED_PORT & 0xF0) | (mask & 0x0F);
}

static void waitMs(uint16_t ms)
{
	while (ms--)
	_delay_ms(1);
}

static void beep(uint16_t halfUs, uint16_t ms)
{
	uint32_t toggles = (uint32_t)ms * 1000 / halfUs;

	while (toggles--)
	{
		BUZ_PORT ^= (1 << BUZ_BIT);

		for (uint16_t t = 0; t < halfUs; t += 10)
		_delay_us(10);
	}

	BUZ_PORT &= ~(1 << BUZ_BIT);
}

void initHardware(void)
{
	LED_DDR |= 0x0F;
	setLEDs(0);

	BUZ_DDR |= (1 << BUZ_BIT);
	BUZ_PORT &= ~(1 << BUZ_BIT);
}

void updateLED(int event)
{
	if (event == EVT_WIN)
	{
		for (uint8_t i = 0; i < 4; i++)
		{
			setLEDs(1 << i);
			waitMs(200);
		}
	}
	else if (event == EVT_LOSS)
	{
		for (uint8_t i = 0; i < 3; i++)
		{
			setLEDs(0x0F);
			waitMs(250);
			setLEDs(0);
			waitMs(250);
		}
	}

	setLEDs(0);
}

void updateBuzzer(int event)
{
	switch (event)
	{
		case EVT_MOVE:
		beep(250, 50);
		break;

		case EVT_INVALID:
		beep(1000, 150);
		break;

		case EVT_WIN:
		for (uint8_t i = 0; i < 3; i++)
		{
			beep(250, 100);
			waitMs(100);
		}
		break;

		case EVT_LOSS:
		beep(1000, 1000);
		break;
	}
}
