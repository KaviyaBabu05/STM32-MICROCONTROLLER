#include "stm32f401xe.h"
#define GPIOAEN  (1U<<0)
#define BUTTON   (1U<<9)

int main()
{
	RCC->AHB1ENR |= GPIOAEN;

	GPIOA->MODER |= 0X00005555UL;
	GPIOA->PUPDR |= 0X55555555UL;

	while(1)
	{
		if(!(GPIOA->IDR & BUTTON))
		{
			GPIOA->ODR |= 0XFFUL<<0U;
		}
		else
		{
			GPIOA->ODR &= ~(0XFFUL<<0U);
		}
	}
}

