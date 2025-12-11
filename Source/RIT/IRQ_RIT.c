/*********************************************************************************************************
**--------------File Info---------------------------------------------------------------------------------
** File name:           IRQ_RIT.c
** Last modified Date:  2014-09-25
** Last Version:        V1.00
** Descriptions:        functions to manage T0 and T1 interrupts
** Correlated files:    RIT.h
**--------------------------------------------------------------------------------------------------------
*********************************************************************************************************/
#include "LPC17xx.h"
#include "RIT.h"
#include "../led/led.h"
#include "../GLCD/GLCD.h"
#include "../game.h"
#include "../timer/timer.h"

/******************************************************************************
** Function name:		RIT_IRQHandler
**
** Descriptions:		REPETITIVE INTERRUPT TIMER handler
**
** parameters:			None
** Returned value:		None
**
******************************************************************************/

volatile int down=0;


void RIT_IRQHandler (void)
{
	if ((LPC_GPIO1->FIOPIN & (1 << 29)) == 0) {  // Joystick UP pressed
		pacManDirection = UP;  // Set Pac-Man's direction to UP
	}
	// Check Joystick RIGHT
	else if ((LPC_GPIO1->FIOPIN & (1 << 28)) == 0) {  // Joystick RIGHT pressed
		pacManDirection = RIGHT;  // Set Pac-Man's direction to RIGHT
	}
	// Check Joystick LEFT
	else if ((LPC_GPIO1->FIOPIN & (1 << 27)) == 0) {  // Joystick LEFT pressed
		pacManDirection = LEFT;  // Set Pac-Man's direction to LEFT
	}
	// Check Joystick DOWN
	else if ((LPC_GPIO1->FIOPIN & (1 << 26)) == 0) {  // Joystick DOWN pressed
		pacManDirection = DOWN;  // Set Pac-Man's direction to DOWN
	}
	
	// Button debouncing
	static char debounceCounter = 0;
	static char paused = 0;
	
	if ((LPC_GPIO2->FIOPIN & (1 << 10)) == 0) { 
        debounceCounter++;

        if (debounceCounter == 2) { // Valid button press detected
            if (paused == 0) {
                GUI_Text(102, 120, (uint8_t *)"PAUSE", Red, White);
                disable_timer(0);
                disable_timer(1);
                paused = 1; // Set paused state
            } else if (paused == 1) {
							
				drawSquare(98, 145, 116, 139, Black);
                enable_timer(0);
                enable_timer(1);
                paused = 0; // Resume game
            }
        }
    } else { // Button released
        debounceCounter = 0; // Reset debounce counter
        reset_RIT(); // Reset the RIT
        NVIC_EnableIRQ(EINT0_IRQn); // Re-enable external interrupt for button 0
        LPC_PINCON->PINSEL4 |= (1 << 20); // External interrupt 0 pin selection
    }
	// Clear interrupt flag
	LPC_RIT->RICTRL |= 0x1;
	return;
}

/******************************************************************************
**                            End Of File
******************************************************************************/
