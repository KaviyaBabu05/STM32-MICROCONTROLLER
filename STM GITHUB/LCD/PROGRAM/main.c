#include"stm32f401xe.h"
#include"stdint.h"

#define RS  (1U<<0)
#define RW  (1U<<1)
#define EN  (1U<<2)

void LCD_INIT();
void LCD_GPIO();
void LCD_COMMAND(uint32_t cmd);
void LCD_DATA(uint32_t data);
void LCD_PRINT(char *print);
void DELAY(uint32_t ms);

int main()
{
    LCD_GPIO();
	LCD_INIT();

		LCD_COMMAND(0x80);
		LCD_PRINT("BHARGAVI");
		LCD_COMMAND(0xC0);
		LCD_PRINT("EMBEDDED");
		DELAY(10);

		while(1)
			{
			LCD_COMMAND(0x18);
			DELAY(10);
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
		for(j=0; j<16000; j++);
}
