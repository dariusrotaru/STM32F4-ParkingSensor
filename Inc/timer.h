#ifndef TIMER_H_
#define TIMER_H_

#define GPIOAEN			(1U<<0)
#define GPIOBEN			(1U<<1)
#define TIM3EN			(1U<<1)
#define CR1_CEN			(1U<<0)

#include "stm32f4xx.h"
#include <stdint.h>

void Tim2Init1MHz(void);
void DelayUs(uint32_t us);
#endif /* TIMER_H_ */
