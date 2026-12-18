#include "stm32f401xe.h" //SS
#define GPIOAEN  (1U<<0)

int main()
{
	unsigned int cc[11]={0xBF,0x86,0xDB,0xCF,0xE6,0xED,0xFD,0x87,0xFF,0xEF,0X00};
	unsigned int i,j;

	RCC->AHB1ENR |=  GPIOAEN;//RCC_AHB1ENR_GPIOAEN ;

	GPIOA->MODER |= 0x00005555UL; //0101 0101 0101 0101 (GPIOA->MODER SET THE REGISTER PINS INPUT OR PUTPUT)

	while(1)
	{
		for(j=0;j<11;j++)
		{
			GPIOA->ODR = cc[j]; // 110000
			for(i=0;i<1000000;i++);//DELAY FOR STM WE HAVE TO PUT DELAY IN (F0R)
		}

	}
}
