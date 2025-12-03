#include "ultrasonic.h"




void HC_SRO4_Init(void){
	RCC->AHB1ENR |= (1 << 0);

	GPIOA->MODER &= ~(0x3 << 0);
	GPIOA->MODER |=  (0x1 << 0);
	GPIOA->OTYPER &= ~(1 << 0);

	GPIOA->MODER &= ~(0x3 << 2);
	GPIOA->MODER |=  (0x2 << 2);
	GPIOA->AFR[0] &= ~(0xF << 4);
	GPIOA->AFR[0] |=  (0x1 << 4);

	RCC->APB1ENR |= (1 << 0);

	TIM2->PSC = 16 - 1;
	TIM2->ARR = 0xFFFF;

	TIM2->CCMR1 &= ~(0xFF << 8);
	TIM2->CCMR1 |= (1 << 8);

	TIM2->CCER &= ~(1 << 5);
	TIM2->CCER |=  (1 << 4);

	TIM2->CR1 |= (1 << 0);
}


uint32_t HC_SRO4_ReadDistanceCm(void){
	uint32_t start_time, end_time, pulse_width;
	uint32_t timeout;

	TIM2->SR &= ~(1 << 2);
	TIM2->CNT = 0;

	TIM2->CCER &= ~(1 << 5);

	GPIOA->ODR |= (1 << 0);
	DelayUs(15);
	GPIOA->ODR &= ~(1 << 0);

	timeout = 50000;
	while (!(TIM2->SR & (1 << 2)) && --timeout) {
		if (TIM2->CNT > 60000) return 0xFFFF;
	 }
	 if (!timeout) return 0xFFFF;

	 start_time = TIM2->CCR2;
	 TIM2->SR &= ~(1 << 2);

	 TIM2->CCER |=  (1 << 5);

	 timeout = 50000;
	 while (!(TIM2->SR & (1 << 2)) && --timeout) {
		 if (TIM2->CNT > 30000) return 0xFFFF;
	 }
	 if (!timeout) return 0xFFFF;

	 end_time = TIM2->CCR2;
	 TIM2->SR &= ~(1 << 2);

	 if (end_time >= start_time) pulse_width = end_time - start_time;
	 else pulse_width = (0xFFFF - start_time) + end_time + 1;

	 uint32_t distance_cm = (pulse_width * 343) / 20000;

	 return distance_cm;
}
