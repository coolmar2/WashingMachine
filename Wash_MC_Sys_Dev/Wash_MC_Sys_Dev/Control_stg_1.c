/*
 * FileName: Control_stg.c
 * version: 3
 * 
 * Created: 1/31/2024 8:33:43 AM
 * Author : Omar Mostafa
 *
 * Operations: Describe what this program do.
 *		This is a multi-module program,
 *		the goal is to emulate the functionality of a washing machine.
 *		The machine requests the start button to be push to begin the program,
 *		afterwards it will request for a temperature selection. Once the temperature
 *		has been selected, it will go through a series of agitations, draining, and rinsing to complete the wash.
 *		There is also the factor of the door being open, which will not allow it to start.
 *
 * Hardware Connection:
 *  ATmega2560			Hardware
 *  PORTC.0x7			LED on Light and Switch board
 *  PORTA				Push Buttons on Lights and Switches Board
 */ 

#include <avr/io.h>
#include "Debugger.h"
#include <util/delay.h>
#include "wash_cycle.h"

#define F_CPU 16000000UL

//Function Prototypes
void io_init(void);

int main(void)
{
	
	//initializing Ports and debug
    initDebug();
	io_init();
	
	//defining local variables
	uint16_t round2;
	uint16_t temp;
	
	//reset temp selection
	temp = 0x00;
	
	
    while (1) 
    {
		
		//waiting for push button to be pressed
		while (Start != 0x01)
		{
			
		}
		
		//delay for hardware bouncing
		_delay_ms(100);
			
		while (PINA == 0x00)
		{
			
		}
		
		
		//While door is open, indicate it and wait until it is closed
		while (Door_open == 0x10) 
		{
			Indicator = DoorLED;
		}
		
		//reset indicator
		Indicator = 0x00;
		
		_delay_ms(200);
		
		
		//only proceed when start has been released
		while (Start != 0x01)
		{
			
			//check for which of the first three bits have been pressed
			switch (TempSelect)
			{
				case Cold:
				{
					//setting the value
					temp = 0x02;
					break;
				}
				
				case Hot:
				{
					temp = 0x08;
					break;
				}
				case Warm:
				{
					temp = 0x04;
					break;
				}
			}
			
		}
		
				_delay_ms(100);
				
				
		//use the value that was just set to determine which valves should be opened then closed
		switch (temp)
		{
			case Cold:
			{
				Cold_fill();
				round2 = 0x02;
				break;
			}
		
			case Hot:
			{
				Hot_fill();
				round2 = 0x08;
				break;
			}
			case Warm:
			{
				Warm_fill();
				round2 = 0x04;
				break;
			}
		}
		
		//run agitation function for 4 seconds
		agitation(4000);
		
		//run draining function
		draining();
		
		agitation(4000);
		
		draining();
		
		//use the ruond2 value from previous switch case to maintain the same temperature selection even if another botton is pressed
		switch (round2)
		{
			case 0x02:
			{
				Cold_fill();
				break;
			}
			
			case 0x08:
			{
				Hot_fill();
				break;
			}
			case 0x04:
			{
				Warm_fill();
				break;
			}
		}
		
		round2 = 0x00;
		
		//agitate for 12 seconds
		agitation(12000);
		
		rinse();
		
		
		//run program that maintains the end before reseting
		donso();
		
    }
}

void io_init(void)
{
	
	//initializing PORTs
	DDRC = 0xFF;
	PORTC = 0x00;
	DDRK = 0xFF;
	PORTK = 0x00;
	DDRA = 0x00;
	PORTA = 0xFF;
	
	
}