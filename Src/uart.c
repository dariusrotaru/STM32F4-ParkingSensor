#include "uart.h"

#define GPIOAEN			(1U<<0)
#define UART2EN			(1U<<17)

#define SYS_CLK			16000000
#define APB1_CLK		SYS_CLK

#define UART_BAUDRATE	115200

#define CR1_TE			(1U<<3)
#define CR1_RE			(1U<<2)
#define CR1_UE			(1U<<13)

#define SR_TXE			(1U<<7)
#define SR_RXNE			(1U<<5)


static void UartSetBaudRate(USART_TypeDef *USARTx,  uint32_t PerihClk, uint32_t BaudRate);
static uint16_t ComputeUartBaudRate(uint32_t PerihClk, uint32_t BaudRate);

void Uart2Write(int ch);

int __io_putchar(int ch){
	Uart2Write(ch);
	return ch;
}

void Uart2RxTxInit(void){

	//Configure uart gpio pin.
	//Enable clock access to gpioa.
	RCC->AHB1ENR |= GPIOAEN;
	//Set PA2 mode to alternate function mode.
	GPIOA->MODER &= ~(1<<4);
	GPIOA->MODER |=  (1<<5);
	//Set PA2 alternate function type to USART2_TX(AF07).
	GPIOA->AFR[0] |=  (1U<<8);
	GPIOA->AFR[0] |=  (1U<<9);
	GPIOA->AFR[0] |=  (1U<<10);
	GPIOA->AFR[0] &= ~(1U<<11);

	//Set Pa3 to alternate function
	GPIOA->MODER &= ~(1<<6);
	GPIOA->MODER |=  (1<<7);
	//Set Pp3 to UART2_RX
	GPIOA->AFR[0] |=  (1U<<12);
	GPIOA->AFR[0] |=  (1U<<13);
	GPIOA->AFR[0] |=  (1U<<14);
	GPIOA->AFR[0] &= ~(1U<<15);

	//Configure UART module.
	//Enable clock access to UART2.
	RCC->APB1ENR |= UART2EN;
	//Configure the uart baudrate.
	UartSetBaudRate(USART2, APB1_CLK, UART_BAUDRATE);
	//Configure the transfer direction.
	USART2->CR1  = CR1_TE;
	USART2->CR1 |= CR1_RE;
	//Enable uart module
	USART2->CR1 |= CR1_UE;

}

char Uart2Read(){
	//Make sure the recieve data register is NOT empty.
	while(!(USART2->SR & SR_RXNE)){}
	// return data
	return USART2->DR;
}

void Uart2Write(int ch){
	//Make sure the transmit data register is empty.
	while(!(USART2->SR & SR_TXE)){}
	//Write to transmit data register
	USART2->DR = (ch & 0xFF);
}

static void UartSetBaudRate(USART_TypeDef *USARTx,  uint32_t PerihClk, uint32_t BaudRate){
	USARTx->BRR = ComputeUartBaudRate(PerihClk, BaudRate);
}

static uint16_t ComputeUartBaudRate(uint32_t PerihClk, uint32_t BaudRate){
	return ((PerihClk + (BaudRate/2U))/BaudRate);
}
