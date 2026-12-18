#include"stm32f401xe.h"
#include"stdint.h"
//#define GPIOAEN (0X01UL<<0U)

void TIM2_DELAY(uint32_t ms);

int main()
{
	//S. ENABLE  APB1ENR REGISTER.119.RM.
	RCC->AHB1ENR |= 0X1UL<<0U;
	//RCC->AHB1ENR |= GPIOAEN;

	//MODER 5,6 PIN.
	GPIOA->MODER |= 0X1UL<<10U;

	GPIOA->MODER |= 0X1UL<<12U;
	while(1)
	{
		GPIOA->ODR = 0X3UL<<5U;
		TIM2_DELAY(1000);

		GPIOA->ODR = 0X0UL<<5U;
		TIM2_DELAY(1000);
	}
}


void TIM2_DELAY(uint32_t ms)
{

	//S-> "TIMER BLOCK DIAGRAM" - IN R.M.317.

	//S. ENABLE  APB1ENR REGISTER.119.RM.
	RCC->APB1ENR |= RCC_APB1ENR_TIM2EN;

	TIM2->PSC = 16000 - 1 ; //SET PRESCALAR VALUES. MAXIMUM VALUE=16000 for 1Sec.

	TIM2->ARR = ms ;  //Determines the maximum count value for the timer.

	TIM2->CNT = 0 ; //The timer starts counting from the beginning.

	//S.TIM2 control register 1 (TIMx_CR1).COUNTER ENABLE .353.
	TIM2->CR1 |= TIM_CR1_CEN; // When set, the timer begins to count.

	//S. TIM2 STATUS register.ENABLE INTERRUPT FLAG UIF.359.
	while(!(TIM2->SR & TIM_SR_UIF));

	TIM2->SR &= ~TIM_SR_UIF;//reset
}
