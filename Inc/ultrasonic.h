#ifndef ULTRASONIC_H_
#define ULTRASONIC_H_

#include "stm32f4xx.h"
#include <stdint.h>
#include "timer.h"

#define GPIOAEN     	(1U<<0)
#define PA1				(1U<<1)
#define PA6				(1U<<6)

#define TRIG_PIN		PA1
#define ECHO_PIN		PA6

#define TRIG_PIN_RESET	(PA1<<16)
#define ECHO_PIN_RESET	(PA6<<16)

#define PA1_MODE		(1U<<2)
#define PA6_MODE		((1U<<12)|(1U<<13))

void HC_SRO4_Init(void);
uint32_t HC_SRO4_ReadDistanceCm(void);


#endif /* ULTRASONIC_H_ */
