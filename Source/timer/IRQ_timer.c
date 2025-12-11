/*********************************************************************************************************
**--------------File Info---------------------------------------------------------------------------------
** File name:           IRQ_timer.c
** Last modified Date:  2014-09-25
** Last Version:        V1.00
** Descriptions:        functions to manage T0 and T1 interrupts
** Correlated files:    timer.h
**--------------------------------------------------------------------------------------------------------
*********************************************************************************************************/
#include <string.h>
#include "LPC17xx.h"
#include "timer.h"
#include "../GLCD/GLCD.h" 
#include "../TouchPanel/TouchPanel.h"
#include <stdio.h> /*for sprintf*/
#include "../game.h"
#include "../RIT/RIT.h"

/******************************************************************************
** Function name:		Timer0_IRQHandler
**
** Descriptions:		Timer/Counter 0 interrupt handler
**
** parameters:			None
** Returned value:		None
**
******************************************************************************/


void TIMER0_IRQHandler (void)
{
	char score_in_char[11] = "";
	sprintf(score_in_char, "Score: %d", score);
	GUI_Text(20, 300, (uint8_t *) score_in_char, Blue, White);
	
	GUI_Text(70, 270, (uint8_t *) "Lives: ", Green, Black);
	int i, j, l;
	for (l = 0; l < lives; l++){
		
		drawSquare(120 + l * (15 + 5), 135 + l * (15 + 5), 270, 285, PACMAN_COLOR);
	}
	
	movePacMan(pacManDirection);
	
	LPC_TIM0->IR = 1;			/* clear interrupt flag */
	return;
}


/******************************************************************************
** Function name:		Timer1_IRQHandler
**
** Descriptions:		Timer/Counter 1 interrupt handler
**
** parameters:			None
** Returned value:		None
**
******************************************************************************/
void TIMER1_IRQHandler (void)
{
	static uint8_t time = 60;
	if (time > 0) {
		time --;
	} 
	else {
		disable_RIT();
		disable_timer(0);
		disable_timer(1);
		GUI_Text(85, 130, (uint8_t *) "GAME OVER", Red, White);
	}
	
	char time_in_char[10] = "";
	sprintf(time_in_char, "Time: %02d", time);
	GUI_Text(120, 300, (uint8_t *) time_in_char, Blue, White);
	
	LPC_TIM1->IR = 1;			/* clear interrupt flag */
	return;
}
/******************************************************************************
**                            End Of File
******************************************************************************/
