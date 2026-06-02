/*
 * adc.h
 *
 *  Created on: 23 May 2026
 *      Author: Windows
 */

#ifndef ADC_H_
#define ADC_H_

#include <stdint.h>

#define RCC_BASE		(0x40023800UL)
#define GPIOA_BASE		(0x40020000UL)
#define ADC1_BASE		(0x40012000UL)

#define RCC_AHB1ENR 	(*(volatile uint32_t *)(RCC_BASE + 0x30))
#define RCC_APB2ENR 	(*(volatile uint32_t *)(RCC_BASE + 0x44))

#define GPIOA_MODER		(*(volatile uint32_t *)(GPIOA_BASE + 0x00))

#define ADC1_CR1			(*(volatile uint32_t *)(ADC1_BASE + 0x04))
#define ADC1_CR2			(*(volatile uint32_t *)(ADC1_BASE + 0x08))
#define ADC1_SR				(*(volatile uint32_t *)(ADC1_BASE + 0x00))
#define ADC1_DR				(*(volatile uint32_t *)(ADC1_BASE + 0x4C))


void ADC_Init(void);
uint16_t ADC_Read(void);

#endif /* ADC_H_ */
