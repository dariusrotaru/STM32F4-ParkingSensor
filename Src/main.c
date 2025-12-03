#include <stm32f4xx.h>
#include <stdint.h>
#include <stdio.h>
#include "timer.h"
#include "uart.h"
#include "ultrasonic.h"
#include "parkingSystem.h"

uint32_t actualDistance;

int main(void) {
    Uart2RxTxInit();
    HC_SRO4_Init();
    Tim3Init1MHz();
    GPIOB_Init();
    DelayUs(100);

    while (1) {
    	//GPIOB_SanityCheck();
        uint32_t distance = HC_SRO4_ReadDistanceCm();
        printf("Distance: %lu cm\r\n", distance);
        ParkingUpdate(distance);
        DelayUs(60000);
    }
}
