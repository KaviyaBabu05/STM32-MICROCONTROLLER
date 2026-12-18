#include "stm32f401xe.h"
#include "stdint.h"

#define GPIOAEN (1U << 0)
#define PA2 (1U << 2)  // USART2_TX
#define PA3 (1U << 3)  // USART2_RX
#define USART2EN (1U << 17)

#define CR1_TE (1U << 3)
#define CR1_RE (1U << 2)
#define CR1_UE (1U << 13)
#define SR_TXE (1U << 7)
#define SR_RXNE (1U << 5)

#define SYS_FREQ 16000000
#define APB1CLK SYS_FREQ
#define USART_BAUDRATE 9600

void USART2_TX_RX_INIT()
{
    // Enable clock access to GPIOA and USART2
    RCC->AHB1ENR |= GPIOAEN;
    RCC->APB1ENR |= USART2EN;

    /* 2. Set PA2 to alternate function mode */
    GPIOA->MODER &=~(1U<<4); //10: Alternate function mode
    GPIOA->MODER |= (1U<<5);

    /* 3. Set PA2 alternate function type to USART2_TX - AF7  */
    GPIOA->AFR[0] |=(1U<<8); //0111: AF7
    GPIOA->AFR[0] |=(1U<<9);
    GPIOA->AFR[0] |=(1U<<10);
    GPIOA->AFR[0] &=~(1U<<11);

    /* 4. Set PA3 to alternate function mode */
    GPIOA->MODER &=~(1U<<6);
    GPIOA->MODER |= (1U<<7);
    /* 5. Set PA3 alternate function type to USART2_RX - AF7  */
    GPIOA->AFR[0] |=(1U<<12);
    GPIOA->AFR[0] |=(1U<<13);
    GPIOA->AFR[0] |=(1U<<14);
    GPIOA->AFR[0] &=~(1U<<15);

    // Configure USART2
    USART2->BRR = APB1CLK/USART_BAUDRATE;

    /* 8. Configure Transfer direction */
    USART2->CR1 |= CR1_TE; //Transmitter
    USART2->CR1 |= CR1_RE; //Receiver

    /* 9. Enable USART module  */
    USART2->CR1 |= CR1_UE;
}

void USART2_WRITE(char dat)
{
    // Wait until transmit data is empty
	//while (!(USART2->SR & SR_TXE));

    USART2->DR = dat;
    // Wait until transmission is complete
    while (!(USART2->SR & SR_TXE)); // Transmit data register empty.
    //It indicates whether the transmit data register (TDR) is empty,meaning that it's ready to accept new data for transmission.
}

char USART2_READ()
{
    // Wait until receive data is not empty
    while (!(USART2->SR & SR_RXNE));

    // Read from USART2
    return USART2->DR;
}


int main()
{
    USART2_TX_RX_INIT();

    while (1)
    {
        USART2_WRITE('A');

        for (int i = 0; i < 100000; ++i);

        char received = USART2_READ();

        USART2_WRITE(received);
    }
}
