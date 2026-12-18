#include "stm32f401xe.h"
#include "stdint.h"

void TIM2_COUNTER();

int main()
{

	RCC->AHB1ENR |= 0X1UL<<0U ;

	GPIOA->MODER |= 0X1UL<<10U;

	GPIOA->MODER |= 0X1UL<<12U;
	while(1)
	{
		GPIOA->ODR = 0X3UL<<5U;
		TIM2_COUNTER();

		GPIOA->ODR = 0X0UL<<5U;
		TIM2_COUNTER();
	}
}

void TIM2_COUNTER()
{
	GPIOA->MODER |= 0X0UL<<15U;

	//GPIOA->AFR[1] |= 0X1UL<<28U;

	GPIOA->PUPDR |= 0X1UL<<30U;

	RCC->APB1ENR |= 0X1UL<<0U;

	TIM2->PSC = 1 ;

	TIM2->ARR = 1;

	TIM2->CNT = 0 ;

	TIM2->CR1 |=  TIM_CR1_CEN;

	while(!(TIM2->SR & TIM_SR_UIF));

	TIM2->SR &= ~TIM_SR_UIF;
}
