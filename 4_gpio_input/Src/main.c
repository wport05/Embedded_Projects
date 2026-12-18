#include "stm32f4xx.h"

#define GPIOAEN		(1U<<0)
#define PIN5		(1U<<5)
#define LED_PIN		PIN5

//user push PC13
//enable clock access first ie what bus AHB1 enable register
// GPIOCEN is AHB1 bit 2


#define GPIOCEN	(1U<<2)
#define PIN_13		(1U<<13)
#define BTN_PIN		PIN_13


int main (void)
{
	RCC->AHB1ENR |= GPIOCEN;
	RCC->AHB1ENR |= GPIOAEN;

	//set pa5 output pin
	GPIOA->MODER |=(1U<<10);
	GPIOA->MODER &=~(1U<<11);

	//set pc13 input pin moder 13 both bits need to be 0
	GPIOC->MODER &!~(1U<<26);
	GPIOC->MODER &!~(1U<<27);

	while(1)
	{
		// check button press IDR 13 check input data register
		if (GPIOC->IDR & BTN_PIN)
		{
			//turn on
			GPIOA->BSRR = LED_PIN;
		}
		else{
			//turn off
		GPIOA->BSRR = (1U<<21);
		}
	}
}
