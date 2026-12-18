#include"stm32f401xe.h"
#include"stdint.h"

#define GPIOAEN (0X1UL<<0U)//GPIOA ENABLE. //NEXT-> ALTERNATE FUNCTOIN MAPPING(D.S).45.
#define MODER15_AF_0010 (0X2UL<<30U) //01: Alternate function mode.
#define AFRH15_AF01_0001 (0X1UL<<28U) //SEARCH IN R.M.GPIO alternate function high register. 163.AF1->0001 .BECAUSE OF TIM2_CH1 AVALABLE ONLY IN AF1.
#define PUPDR15_PULLDOWN (0X2UL<<30U) //01 : PULLDOWN METHOD.R.M.159.

#define TIM2EN (0X1UL<<0U) //RCC APB1 peripheral clock enable register->TIMER2 ENABLE 0TH BIT.
#define CC1E_0001 (0X1UL<<0U) // S.capture/compare enable register.366.R.M.0TH BIT ENABLED.
#define CEN_0001 (0X1UL<<0U) //TIM1 control register 1. ENABLE THE COUNTER AVAILABLE IN 0TH BIT.353.

void TIMER2_PWM();
void TIMER2_PWM_DECREMENT();
void TIMER2_PWM_INCREMENT();

int main()
{
	TIMER2_PWM();
	while(1)
	{
		TIMER2_PWM_INCREMENT();
		for(int i=0;i<10000;i++);
		TIMER2_PWM_DECREMENT();
		for(int i=0;i<10000;i++);
	}
}

void TIMER2_PWM()
{
	RCC->AHB1ENR |= GPIOAEN;

	GPIOA->MODER |= MODER15_AF_0010;

	GPIOA->AFR[1] |= AFRH15_AF01_0001;

	GPIOA->PUPDR |= PUPDR15_PULLDOWN;

	RCC->APB1ENR |= TIM2EN;

	TIM2->PSC = 16000 - 1 ;

	TIM2->ARR = 100;

	TIM2->CNT = 0 ;

	TIM2->CCMR1 |= (0X6UL << 4U); // Configure 110: PWM mode 1 .R.M.299.[S->capture/compare mode register 1 ]

	TIM2->CCER |= CC1E_0001;// Enable output  Channel 1.

	TIM2->CR1 = CEN_0001;
}


//TIMER2_PWM_INCREMENT(): Increases PWM duty cycle from 0 to 100.
//TIMER2_PWM_DECREMENT(): Decreases PWM duty cycle from 100 to 0.

void TIMER2_PWM_INCREMENT()
{
	int i;
	TIM2->CCR1 = 0;  // Initialize duty cycle to 0.
	for(i=0;i<=100;i+=10)
	{
		TIM2->CCR1 = i;
		while(!(TIM2->SR & TIM_SR_UIF));
		TIM2->SR &= ~TIM_SR_UIF;
	}
}

void TIMER2_PWM_DECREMENT()
{
	int i;
	TIM2->CCR1 = 100; // Initialize duty cycle to 100.
	for(i=100;i>=0;i-=10)
	{
		TIM2->CCR1 = i;
		while(!(TIM2->SR & TIM_SR_UIF));
		TIM2->SR &= ~TIM_SR_UIF;
	}
}
