
void ms_Delay(uint16_t);
void Delay_1ms(void);
void Delay_10us(void);

/******************************************************************************************************************************
*
*	Module:			ms_delay(void)
*
*	Description:		This function will make continous calls to the delay_1ms() function until the desired amount of time has elasped.
*
*	Parameters:		This function receives the total number of milliseconds to delay as a parameters and returns no values
*
*	Resources:		Requires the delay_1ms() function.
*
*	Author:			Jeffrey J. Richardson			Date:	October 28, 2011
*
*	Mofified by:	Prajesh Sivakaran				Date:	November 15, 2023
*
*	Warnings:		The accuracy of this function depends on the accuracy of the base 1 millisecond delay function
*
*******************************************************************************************************************************/
void ms_Delay(uint16_t msec)
{
	uint16_t count;			// declare an appropriate variable here!

	for (count = 0; count < msec; count++)			// create a for loop around this delay
	{
		Delay_1ms();
	}
}


/******************************************************************************************************************************
*
*	Module:		Delay_1ms(void)
*
*	Description:	This function utilizes Timer 1 to create a 1 millisecond delay by preloading and counting timer ticks
*			until the appropriate amount of time has elapsed.
*
*	Parameters:		This function receives no parameters and returns no values
*
*	Resources:		Timer1
*
*	Author:			Jeffrey J. Richardson			Date:	October 28, 2011
*
*	Modified by:	Prajesh Sivakaran				Date:	November 15, 2023
*	
*
*	Warnings:		This function requires dedicated use of Timer 1.  Other functions like PWM may not use this resource!!
*
*******************************************************************************************************************************/
void Delay_1ms(void)
{
	TCCR1A = 0x00;					// set timer for "normal port operation"


	TCNT1 = 65286;						// preload the timer/counter to count enough ticks for 1mS to elapse
	TCCR1B = 0x03;					// select an appropriate clock source 

	while( (TIFR1 & 0x01) == 0)		// wait for the timer to overflow by monitoring the timer overflow flag - bit 0 in TIFR0
	{
	}
	
	TCCR1B = 0x00;						// stop counting by setting the clock select bit to a zero = no clock source selected

	TIFR1 = TIFR1 | 0x01;			// clear the timer overflow flag for next time.  Flag is cleared by writing a '1' to it.

}

/******************************************************************************************************************************
*
*	Module:		Delay_1ms(void)
*
*	Description:	This function utilizes Timer 1 to create a 10 microsecond delay by preloading and counting timer ticks
*			until the appropriate amount of time has elapsed.
*
*	Parameters:		This function receives no parameters and returns no values
*
*	Resources:		Timer1
*
*	Author:			Jeffrey J. Richardson			Date:	October 28, 2011
*
*	Modified by:	Prajesh Sivakaran				Date:	November 15, 2023
*
*
*	Warnings:		This function requires dedicated use of Timer 1.  Other functions like PWM may not use this resource!!
*
*******************************************************************************************************************************/
void Delay_10us(void)
{
	TCCR1A = 0x00;					// set timer for "normal port operation"


	TCNT1 = 65516;						// preload the timer/counter to count enough ticks for 1mS to elapse
	TCCR1B = 0x02;					// select an appropriate clock source

	while( (TIFR1 & 0x01) == 0)		// wait for the timer to overflow by monitoring the timer overflow flag - bit 0 in TIFR0
	{
	}
	
	TCCR1B = 0x00;						// stop counting by setting the clock select bit to a zero = no clock source selected

	TIFR1 = TIFR1 | 0x01;			// clear the timer overflow flag for next time.  Flag is cleared by writing a '1' to it.

}