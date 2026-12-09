// port and pin for LED?
// PORT:A  PIN:5
// RCC resetting clock control

#define PERIPH_BASE				(0x40000000UL)
#define AHB1_PERIPH_OFFSET		(0x00020000UL)
#define AHB1_PERIPH_BASE		(PERIPH_BASE + AHB1_PERIPH_OFFSET)
#define GPIOA_OFFSET			(0x0000U) // 0x0000 0000 same as

#define GPIOA_BASE				(AHB1_PERIPH_BASE + GPIOA_OFFSET)

#define RCC_OFFSET				(0x00003800UL)
#define RCC_BASE				(AHB1_PERIPH_BASE + RCC_OFFSET)

#define RCC_AHB1EN_R_OFFSET		(0x30UL)
#define RCC_AHB1EN_R			(*(volatile unsigned int *)(RCC_BASE + RCC_AHB1EN_R_OFFSET))

#define MODE_R_OFFSET			(0x00UL)
#define GPIOA_MODE_R			(*(volatile unsigned int *)(GPIOA_BASE + MODE_R_OFFSET))

#define OD_R_OFFSET				(0x14UL)
#define GPIOA_OD_R				(*(volatile unsigned int *)(GPIOA_BASE + OD_R_OFFSET))

#define GPIOAEN					(1U<<0) //shift 1 at position 0 32 bit reg

#define PIN5					(1U<<5)
#define LED_PIN					PIN5

/*    (1U<<10) //set bit 10 to 1
 * &=~(1U<<11) //set bit 11 and only 11 to 0 */

int main (void)
{
	// enable clock access to GPIOA
	RCC_AHB1EN_R |= GPIOAEN;

	// set PA5 as output pin
	GPIOA_MODE_R |= (1U<<10);
	GPIOA_MODE_R &=~(1U<<11);

	while(1)
	{
		//turn led on pa5 high
		//GPIOA_OD_R |= LED_PIN;

		// toggle pa5
		GPIOA_OD_R ^= LED_PIN; // ^= is the toggle operator
		for (int i = 0 ; i < 1000000; i++){};

	}



}

