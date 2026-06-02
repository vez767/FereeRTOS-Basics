/*
 * adc.c
 *
 *  Created on: 23 May 2026
 *      Author: Windows
 */

#include <stdint.h>
#include "adc.h"

void ADC_Init(void){

	RCC_AHB1ENR |= (1U << 0); // GPIOA
	RCC_APB2ENR |= (1U << 8);// ADC1

	GPIOA_MODER |= (3U << 0); // Analogue Mode

	ADC1_CR2 |= (1U << 0); // ADON

	ADC1_CR1 &= ~(3U << 24);
	ADC1_CR1 |= (2U <<24); // RES - 8 bit
}

uint16_t ADC_Read(void){

	ADC1_CR2 |= (1 << 30); // SWSTART

	while(!(ADC1_SR & (1 << 1))); // EOC Flag

	return ADC1_DR;
}

