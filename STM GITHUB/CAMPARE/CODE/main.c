#include"stm32f401xe.h"
#include"stdint.h"

//S.General-purpose timer block diagram.317.R.M.
#define GPIOAEN (0X1UL<<0U)//GPIOA ENABLE. //NEXT-> ALTERNATE FUNCTOIN MAPPING(D.S).45.
#define MODER15_AF_0010 (0X2UL<<30U) //01: Alternate function mode.
#define AFRH15_AF01_0001 (0X1UL<<28U) //SEARCH IN R.M.GPIO alternate function high register. 163.AF1->0001 .BECAUSE OF TIM2_CH1 AVALABLE ONLY IN AF1.

#define TIM2EN (0X1UL<<0U) //RCC APB1 peripheral clock enable register->TIMER2 ENABLE 0TH BIT.
//#define CC1S_0001 (0X1UL<<0U) //CCMR1 REGISTER.362.
#define CC1E_0001 (0X1UL<<0U) // S.capture/compare enable register.366.R.M.0TH BIT ENABLED.
#define CEN_0001 (0X1UL<<0U) //TIM1 control register 1. ENABLE THE COUNTER AVAILABLE IN 0TH BIT.353.

void TIMER2_OUTPUT_COMPARE();

int main()
{
	TIMER2_OUTPUT_COMPARE();
	while(1);
}

void TIMER2_OUTPUT_COMPARE()
{
	RCC->AHB1ENR |= GPIOAEN;

	GPIOA->MODER |= MODER15_AF_0010;

	GPIOA->AFR[1] |=  AFRH15_AF01_0001;

	RCC->APB1ENR |= TIM2EN;

	TIM2->PSC = 16000 - 1;

	TIM2->ARR = 100;

	TIM2->CNT = 0 ;

	TIM2->CCMR1 |= (0X3UL << 4U);  //011: Toggle - OC1REF toggles when TIMx_CNT=TIMx_CCR1.R.M.362.

	TIM2->CCR1 = 1000; //ASSUME RANDOM VALUES FOR EXAMPLE 500.[CAPTURE COMPARE REGISTER].R.M.369.

	TIM2->CCER |= CC1E_0001;

	TIM2->CR1 = CEN_0001;
}
