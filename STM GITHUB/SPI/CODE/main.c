#include "stm32f401xe.h"
#include "stdint.h"

#define GPIOAEN (1U<<0)

// I HAVE SELECTED SPI-1.
#define SPI1EN (1U<<12) //SP1 ENABLE

#define MSTR (1U<<2) // Master configuration
#define DFF (1U<<11)
#define SPE (1U<<6) //SPI-Peripheral enabled

#define RXNE (1U<<0) //Receive buffer.
#define TXE  (1U<<1) //Transmit buffer.
#define BUSY  (1U<<7) // It is not ready to start a new transaction until the current one is completed.

void GPIOA_INIT();
void SPI1_MASTER_INIT();
void SPI_MO(uint8_t a);
void SPI_MI(uint8_t b);

void GPIOA_INIT()
{
	// Enable Clock Access for GPIOA
	RCC->AHB1ENR |= GPIOAEN;

	// Set P7 as alternate function mode
	GPIOA->MODER |= (1U<<15);
	GPIOA->MODER &= ~(1U<<14);

	// Set P6 as alternate function mode
	GPIOA->MODER |= (1U<<13);
	GPIOA->MODER &= ~(1U<<12);


	// Set P5 as alternate function mode
	GPIOA->MODER |= (1U<<11);
	GPIOA->MODER &= ~(1U<<10);

	// Set P4 as OUTPUT mode
	GPIOA->MODER &= ~(1U<<9);
	GPIOA->MODER |= (1U<<8);

	//Set Alternate Function AF5	in PA7
	GPIOA->AFR[0] |= 0x5UL<<28U; // 0 IS LOW REGISTER. 1 IS HIGH REGISTER.

	//Set Alternate Function AF5	in PA6
	GPIOA->AFR[0] |= 0x5UL<<24;

	//Set Alternate Function AF5	in PA5
	GPIOA->AFR[0] |= 0x5UL<<20;
}

void SPI1_MASTER_INIT()
{
	GPIOA_INIT();
	// Enable Clock access for SPI1
	RCC->APB2ENR |= SPI1EN;

	// 4 MHz is fast enough for good balance between speed and reliability.
	SPI1->CR1 |= 0X08UL; // 0000 1000 (001) whatever select (But varry  the data speed)

	// Select the CPOL and CPHA bits to define one of the four relationships between the data transfer and the serial clock (see Figure 194). This step is not required when the TI mode is selected.
	// Set the DFF bit to define 8- or 16-bit data frame format
	// Configure the LSBFIRST bit in the SPI_CR1 register to define the frame format. This step is not required when the TI mode is selected.
	//If the NSS pin is required in input mode, in hardware mode, connect the NSS pin to a high-level signal during the complete byte transmit sequence. In NSS software mode,set the SSM and SSI bits in the SPI_CR1 register. If the NSS pin is required in output mode, the SSOE bit only should be set. This step is not required when the TI mode is 	selected.
	// Set the FRF bit in SPI_CR2 to select the TI protocol for serial communications.

	// The MSTR and SPE bits must be set (they remain set only if the NSS pin is connected to a high-level signal).
	SPI1->CR1 |= MSTR; // Master configuration
	SPI1->CR1 |= SPE; //SPI-Peripheral enabled
}

void SPI_MO(uint8_t a)
{
	SPI1->DR=a;
	while(!(SPI1->SR & (TXE)));
	while(!(SPI1->SR & (BUSY))); // checks BUSY flag to ensure the SPI is not still busy before allowing further actions.
}

void SPI_MI(uint8_t b)
{
	SPI1->DR=b;
	while(!(SPI1->SR & (RXNE)));
	while(!(SPI1->SR & (BUSY))); //SPI IS NOT BUSY . IT IS EMPTY.
}

#define PA4 (1U<<4)

void SS_ENABLE();
void SS_DISABLE();

int main()
{
	uint32_t i;
	SPI1_MASTER_INIT();

	SS_DISABLE();
	for(i=0;i<1000;i++);

	SS_ENABLE();
	SPI_MO(0X06UL);
	SS_DISABLE();
	for(i=0;i<1000;i++);

	SS_ENABLE();
	SPI_MO(0X02UL);
	SPI_MO(0X00UL);
	SPI_MO(0X00UL);
	SPI_MO('C');
	SS_DISABLE();
	for(i=0;i<1000;i++);

	SS_ENABLE();
	SPI_MO(0X04UL);
	SS_DISABLE();

	while(1);

	return 0;
}

void SS_ENABLE()
{
	GPIOA->ODR &= ~PA4;
}

void SS_DISABLE()
{
	GPIOA->ODR |= PA4;
}
