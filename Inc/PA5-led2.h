/*
 * led_indicator.h
 *
 *  Created on: 24 May 2026
 *      Author: Windows
 */

#ifndef PA5_LED2_H_
#define PA5_LED2_H_

#include <stdint.h>

#define RCC_BASE		(0x40023800UL)
#define GPIOA_BASE		(0x40020000UL)

#define RCC_AHB1ENR 	(*(volatile uint32_t *)(RCC_BASE + 0x30))

#define GPIOA_MODER		(*(volatile uint32_t *)(GPIOA_BASE + 0x00))
#define GPIOA_ODR 		(*(volatile uint32_t *)(GPIOA_BASE + 0x14))


void LED_Init(void);

#endif /* PA5_LED2_H_ */
