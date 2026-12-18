#include "stm32f401xe.h"

#define GPIOAEN (1U<<0)

int main()
{
    unsigned int cc[11] = {
        0x40, 0x79, 0x24, 0x30, 0x19,
        0x12, 0x02, 0x78, 0x00, 0x10, 0xFF
    };

    unsigned int i, j;

    RCC->AHB1ENR |= GPIOAEN;

    GPIOA->MODER |= 0x00005555UL;

    while(1)
    {
        for(j=0; j<11; j++)
        {
            GPIOA->ODR = cc[j];

            for(i=0; i<1000000; i++);
        }
    }
}
