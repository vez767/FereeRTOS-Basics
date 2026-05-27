/*
 * nvic.c
 *
 *  Modified on: 26 May 2026
 *      Author: vez767
 */

#include <stdint.h>
#include "nvic.h"


void ISR_GPIO_Init(void){

	RCC_AHB1ENR |= (1U << 2);

	GPIOC_MODER &= ~(3U << 26);

	GPIOC_PUPDR	&= ~(3U << 26);
	GPIOC_PUPDR |= (2U << 26); // Pull-down
}

void NVIC_Init(void){
	RCC_APB2ENR |= (1U << 14); // SYSCFG EN

	SYSCFG_EXTICR4 &= ~(0xFU << 4);
	SYSCFG_EXTICR4 |= (0x2U << 4); // EXTI13

	EXTI_IMR |= (1U << 13);
	EXTI_FTSR |= (1U << 13);


	NVIC_IPR10 |= (5U << 4); // Set IRQ 40 to Priority 5 to prevent Hard Fault
	NVIC_ISER1 |=  (1U << 8);
}

