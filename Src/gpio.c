#include "stm32f4xx.h"
#include "gpio.h"
#include "timer.h"

void GPIOB_Init(void){
	RCC->AHB1ENR |= GPIOBEN;

	GPIOB->MODER = (PB0_MODE | PB1_MODE | PB2_MODE | PB10_MODE);
}

void GPIOB_SanityCheck(void){
	GPIOB->BSRR = (PB0 | PB1 | PB2 | PB10);
	for(int i = 0; i < 100000; i++){}
	GPIOB->BSRR = (PB0_RESET | PB1_RESET | PB2_RESET | PB10_RESET);
	for(int i = 0; i < 100000; i++){}
}

void GPIOB_GLED_Set(void){
	GPIOB->BSRR |= LED_G;
}
void GPIOB_YLED_Set(void){
	GPIOB->BSRR |= LED_Y;
}
void GPIOB_RLED_Set(void){
	GPIOB->BSRR |= LED_R;
}
void Buzzer_Set(void){
	GPIOB->BSRR = BUZZ;
}

void GPIOB_GLED_Reset(void){
	GPIOB->BSRR |= (LED_G<<16);
}
void GPIOB_YLED_Reset(void){
	GPIOB->BSRR |= (LED_Y<<16);
}
void GPIOB_RLED_Reset(void){
	GPIOB->BSRR |= (LED_R<<16);
}
void Buzzer_Reset(void){
	GPIOB->BSRR = (BUZZ<<16);
}
void Buzzer_PopOff(void){
	Buzzer_Set();
	DelayUs(20);
	Buzzer_Reset();
}

void AllLedsOff(void){
	GPIOB_GLED_Reset();
	GPIOB_YLED_Reset();
	GPIOB_RLED_Reset();
}
