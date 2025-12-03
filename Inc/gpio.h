#ifndef GPIO_H_
#define GPIO_H_

#define GPIOAEN			(1U<<0)
#define GPIOBEN			(1U<<1)


#define PB0				(1U<<0)
#define PB1				(1U<<1)
#define PB2				(1U<<2)
#define PB10			(1U<<10)

#define PB0_RESET		(PB0<<16)
#define PB1_RESET		(PB1<<16)
#define PB2_RESET		(PB2<<16)
#define PB10_RESET		(PB10<<16)

#define LED_G			(PB0)
#define LED_Y			(PB1)
#define LED_R			(PB2)
#define BUZZ			(PB10)

#define PB0_MODE		(1U<<0)
#define PB1_MODE		(1U<<2)
#define PB2_MODE		(1U<<4)
#define PB10_MODE		(1U<<20)

void GPIOB_Init(void);
void GPIOB_SanityCheck(void);
void GPIOB_GLED_Set(void);
void GPIOB_YLED_Set(void);
void GPIOB_RLED_Set(void);
void GPIOB_GLED_Reset(void);
void GPIOB_YLED_Reset(void);
void GPIOB_RLED_Reset(void);
void Buzzer_Set(void);
void Buzzer_Reset(void);
void AllLedsOff(void);
void Buzzer_PopOff(void);

#endif /* GPIO_H_ */
