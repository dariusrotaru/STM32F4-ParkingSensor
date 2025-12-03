#include "timer.h"

void Tim3Init1MHz(void){
	RCC->APB1ENR |= TIM3EN;

	TIM3->PSC = 16 - 1; //16 000 000 / 16 = 1 000 000
	TIM3->ARR = 0xFFFF;
	TIM3->CNT = 0;
	TIM3->CR1 |= (1U<<0);
}

void DelayUs(uint32_t us){
	uint32_t start = TIM3->CNT;
	while((uint16_t)(TIM3->CNT-start) < us){/*busy waiting*/}
}
