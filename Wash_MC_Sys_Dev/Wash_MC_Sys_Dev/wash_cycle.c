/*
 * wash_cycle.c
 *
 * Created: 1/24/2024 11:54:20 AM
 *  Author: Omar Mostafa
 
	Program Goal: This program sets the different functions to be called for in
	Control_stg_1.c. All these functions get utilized more than one and therefore
	defind here
 */ 


#include "wash_cycle.h"


//declare local variables
uint8_t Wave[4] = {0x01, 0x02, 0x04, 0x08};
	
uint8_t mili = 5;

//the following three functions turns on the corresponding LED's then turns them off after 4 seconds	
void Warm_fill(void)
{
	Indicator = (HotLED | ColdLED);
	_delay_ms(4000);
	Indicator = 0x00;
}

void Cold_fill(void)
{
	Indicator = ColdLED;
	_delay_ms(4000);
	Indicator = 0x00;
}

void Hot_fill(void)
{
	Indicator = HotLED;
	_delay_ms(4000);
	Indicator = 0x00;
}



void agitation(uint16_t times)
{


	//take in the desired time and use the following calculation in this for loop to turn for that long.
	for (uint16_t z = 0; z < (times / (2 * (1 * 4) * (512 / 3))); z++)
	{
		
		//Turn Clockwise for a third of the rotation
		for (uint16_t i = 0; i < ((512 / 3) / 2); i++)
		{
			for (uint16_t j = 0; j < 4; j++)
			{
				Machine = Wave[j];
				_delay_ms(5);
			}
			_delay_ms(5);
		}
		
		//Turn Counter-Clockwise for a third of the rotation
		for (uint16_t i = ((512 / 3) / 2); i > 0 ; i--)
		{
			for (uint16_t j = 4; j > 0; j--)
			{
				Machine = Wave[j];
				_delay_ms(5);
			}
			_delay_ms(5);
		}
	}
	Machine = 0x00;
}


//turn on the draining indicator for 4 seconds then turn off
void draining(void)
{
	
	Indicator = DrainLED;
	_delay_ms(4000);
	Indicator = 0x00;
	
}


//turn on drain indicator for 1 second before rinsing
void rinse(void)
{
	Indicator = DrainLED;
	_delay_ms(1000);
	
	
	//rinse for 9 seconds
	for (uint16_t i = 0; i < (9000 / (4 * 5)) ; i++)
	{
		for (uint16_t j = 0; j < 4; j++)
		{
			Machine = Wave[j];
			_delay_ms(5);
		}
		_delay_ms(5);
	}
	
	//reset motor and indicator
	Indicator = 0x00;
	Machine = 0x00;
}	


//indicate machine is done
void donso(void)
{
	//indicate machine is done
	Indicator = DoneLED;
	
	//wait for the door to open
	while (Door_open != 0x10)
	{
		
	}
	
	//indicate that the door is open and wait for it to close
	while (Door_open == 0x10)
	{
		Indicator = DoorLED;
	}
	
	//reset indicator
	Indicator = 0x00;
}

