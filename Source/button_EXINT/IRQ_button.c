#include "button.h"
#include "lpc17xx.h"
#include "timer/timer.h"
#include "RIT/RIT.h"
#include "GLCD.h"
#include "../game.h"


void EINT0_IRQHandler (void)	  	/* INT0														 */
{		
//	NVIC_DisableIRQ(EINT0_IRQn);
//	static char paused = 0;
//	if (paused == 0) {
//		disable_RIT();
//		disable_timer(0);
//		disable_timer(1);
//		GUI_Text(85, 130, (uint8_t *) "PAUSE", Red, White);
//		paused = 1;
//	} else if (paused == 1) {
//		LCD_Clear(Black);
////		int i, j;
////		for (i = 80; i < 9; i++) {
////			for (j = 80; j < 90; j++) {
////				drawCell(3 * i, 3 * j , i, j);
////			}
////		}
//		drawMaze();
//		enable_RIT();
//		enable_timer(0);
//		enable_timer(1);
//		paused = 0;
//	}
//	reset_timer(2);
//	enable_timer(2);
	NVIC_DisableIRQ(EINT0_IRQn);
	LPC_PINCON->PINSEL4 &= ~(1 << 20);
	LPC_SC->EXTINT &= (1 << 0);     /* clear pending interrupt         */
}


void EINT1_IRQHandler (void)	  	/* KEY1														 */
{
	NVIC_DisableIRQ(EINT1_IRQn);		/* disable Button interrupts			 */
	LPC_PINCON->PINSEL4    &= ~(1 << 22);     /* GPIO pin selection */
	LPC_SC->EXTINT &= (1 << 1);     /* clear pending interrupt         */
}

void EINT2_IRQHandler (void)	  	/* KEY2														 */
{
	LPC_SC->EXTINT &= (1 << 2);     /* clear pending interrupt         */    
}


