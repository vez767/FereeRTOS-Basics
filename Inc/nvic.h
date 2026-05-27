/*
 * nvic.h
 *
 *  Modified on: 26 May 2026
 *      Author: Windows
 */

#ifndef NVIC_H_
#define NVIC_H_

#include <stdint.h>


#define RCC_BASE		(0x40023800UL)
#define GPIOC_BASE		(0x40020800UL)
#define SYSCFG_BASE		(0x40013800UL)
#define EXTI_BASE		(0x40013C00UL)

#define RCC_AHB1ENR 	(*(volatile uint32_t *)(RCC_BASE + 0x30))
#define RCC_APB2ENR 	(*(volatile uint32_t *)(RCC_BASE + 0x44))


#define GPIOC_MODER		(*(volatile uint32_t *)(GPIOC_BASE + 0x00))
#define GPIOC_PUPDR		(*(volatile uint32_t *)(GPIOC_BASE + 0x0C))

#define SYSCFG_EXTICR4 	(*(volatile uint32_t *)(SYSCFG_BASE + 0x14))

#define EXTI_IMR 		(*(volatile uint32_t *)(EXTI_BASE + 0x00))
#define EXTI_FTSR 		(*(volatile uint32_t *)(EXTI_BASE + 0x0C))
#define EXTI_PR 		(*(volatile uint32_t *)(EXTI_BASE + 0x14))

#define NVIC_ISER1  (*(volatile uint32_t *)(0xE000E104UL))
#define NVIC_IPR10 (*(volatile uint32_t *)(0xE000E400 + 0x28))

void ISR_GPIO_Init(void);
void NVIC_Init(void);

#endif /* NVIC_H_ */
