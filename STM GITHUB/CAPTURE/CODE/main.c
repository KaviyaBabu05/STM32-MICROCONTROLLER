#include"stm32f401xe.h"
#include"stdint.h"
#include<stdio.h>

//S.General-purpose timer block diagram.317.R.M.
#define GPIOAEN (0X1UL<<0U)//GPIOA ENABLE. //NEXT-> ALTERNATE FUNCTOIN MAPPING(D.S).45.
#define MODER15_AF_0010 (0X2UL<<30U) //10: Alternate function mode.
#define AFRH15_AF01_0001 (0X1UL<<28U) //SEARCH IN R.M.GPIO alternate function high register. 163.AF1->0001 .BECAUSE OF TIM2_CH1 AVALABLE ONLY IN AF1.
#define PUPDR15_PULLUP (0X1UL<<30U) //01 : PULLUP METHOD.R.M.159.

#define TIM2EN (0X1UL<<0U) //RCC APB1 peripheral clock enable register->TIMER2 ENABLE 0TH BIT.
#define CC1S_0001 (0X1UL<<0U) //CCMR1 REGISTER.362.
#define CC1E_0001 (0X1UL<<0U) // S.capture/compare enable register.366.R.M.0TH BIT ENABLED.
#define CEN_0001 (0X1UL<<0U) //TIM2 control register 1. ENABLE THE COUNTER AVAILABLE IN 0TH BIT.353.

#define RS  (1U<<0)
#define RW  (1U<<1)
#define EN  (1U<<2)

void LCD_INIT();
void LCD_GPIO();
void LCD_COMMAND(uint32_t cmd);
void LCD_DATA(uint32_t data);
void LCD_PRINT(char *print);
void DELAY(uint32_t ms);


void TIM2_INPUT_CAPTURE()
{

	RCC->AHB1ENR |= GPIOAEN;

	// Configure PA15 as alternate function (AF1 for TIM2_CH1)
	GPIOA->MODER |= MODER15_AF_0010;
	GPIOA->AFR[1] |= AFRH15_AF01_0001;
	GPIOA->PUPDR |= PUPDR15_PULLUP;

    // Timer 2 configuration
	RCC->APB1ENR |= TIM2EN;
	TIM2->PSC = 16000 - 1 ;// Prescaler (16 MHz / 16000 = 1 kHz).
	TIM2->ARR = 40000 ; // Auto-reload value . M  AXIMUM VALUE 2000.
	TIM2->CNT = 0 ;

	TIM2->CCMR1 |= CC1S_0001;
	TIM2->CCER |= CC1E_0001;
	TIM2->CR1 |= CEN_0001;
}

int main()
{
	char result[50];
	LCD_GPIO();
	LCD_INIT();
	TIM2_INPUT_CAPTURE();
	LCD_COMMAND(0x80);
	LCD_PRINT("CAPTURED VALUE");
	while(1)
	{
		LCD_COMMAND(0xc0);
		sprintf(result,"%05lu",TIM2->CCR1); //CCR1->capture/compare register .369.
		LCD_PRINT(result);
	}
}

void LCD_GPIO()
{
	RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN;  // Enable GPIOA clock
	GPIOA->MODER = 0X155555UL; // Set GPIOA pins as output (for 16 pins)
}

void LCD_INIT()
{
	LCD_COMMAND(0X38);
  	LCD_COMMAND(0X01);
	LCD_COMMAND(0X0C);
	LCD_COMMAND(0X80);
}

void LCD_COMMAND(uint32_t cmd)
{
	GPIOA->ODR = cmd<<3;// Send command (shift left to align with data lines)
	GPIOA->ODR &= ~RS; // GPIOA->ODR = GPIOA->ODR & (~RS) // RS = 0 (Command mode)
	GPIOA->ODR &= ~RW;  // RW = 0 (Write mode)
	GPIOA->ODR |= EN;  // GPIOA->ODR = GPIOA->ODR | (RS). // EN = 1 (Enable pulse)
	DELAY(10);
	GPIOA->ODR &= ~EN; // EN = 0 (End pulse)
}

void LCD_DATA(uint32_t data)
{
	GPIOA->ODR = data<<3;  // Send data (shift left to align with data lines)
	GPIOA->ODR |= RS; // RS = 1 (Data mode)
	GPIOA->ODR &= ~RW; // RW = 0 (Write mode)
	GPIOA->ODR |= EN;  // EN = 1 (Enable pulse)
	DELAY(10);
	GPIOA->ODR &= ~EN;  // EN = 0 (End pulse)
}

void LCD_PRINT(char *print)
{
	while(*print)
	{
		LCD_DATA(*print++);
	}
}

void DELAY(uint32_t ms)
{
	uint32_t i,j;
	for(i=0; i<ms; i++)
		for(j=0; j<1600; j++);
}
