// port and pin for LED?
// PORT:A  PIN:5
// RCC resetting clock control
#include <stdint.h>
#define PERIPH_BASE				(0x40000000UL)
#define AHB1_PERIPH_OFFSET		(0x00020000UL)
#define AHB1_PERIPH_BASE		(PERIPH_BASE + AHB1_PERIPH_OFFSET)
#define GPIOA_OFFSET			(0x0000U) // 0x0000 0000 same as

#define GPIOA_BASE				(AHB1_PERIPH_BASE + GPIOA_OFFSET)

#define RCC_OFFSET				(0x00003800UL)
#define RCC_BASE				(AHB1_PERIPH_BASE + RCC_OFFSET)

#define GPIOAEN					(1U<<0) //shift 1 at position 0 32 bit reg

#define PIN5					(1U<<5)
#define LED_PIN					PIN5

typedef struct
{
	volatile uint32_t dummy[12];
	volatile uint32_t AHB1ENR;	//addr offset 0x30
}RCC_TypeDef;

typedef struct  // each register occupies 4 bytes 32 bits = 4 byte
{
	volatile uint32_t MODER;	//GPIO PORT MODE REGISTER			ADDR OFFSET		0x00
	volatile uint32_t dummy[4]; //takes up space of unused registers in GPIOA
	volatile uint32_t ODR;		//GPIO PORT OUTPUT DATA REGISTER	ADDR OFFSET		0x14

}GPIO_TypeDef;

#define RCC		((RCC_TypeDef*) RCC_BASE)
#define GPIOA		((GPIO_TypeDef*) GPIOA_BASE)

int main (void)
{
	// enable clock access to GPIOA
	RCC->AHB1ENR |= GPIOAEN;
	// set PA5 as output pin
	GPIOA->MODER |= (1U<<10);
	GPIOA->MODER &=~(1U<<11);


	while(1)
	{
		// ^= is the toggle operator
		GPIOA->ODR^= LED_PIN;

		for (int i = 0 ; i < 1000000; i++){};

	}



}

