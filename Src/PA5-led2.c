/*
 * led_indicator.c
 *
 *  Created on: 24 May 2026
 *      Author: Windows
 */

#include <stdint.h>
#include "PA5-led2.h"

void LED_Init(void){

	RCC_AHB1ENR |= (1U << 0); // GPIOA

	GPIOA_MODER &= ~(3U << 10);
	GPIOA_MODER |= (1U << 10); // MODER5 - Output Mode
}
