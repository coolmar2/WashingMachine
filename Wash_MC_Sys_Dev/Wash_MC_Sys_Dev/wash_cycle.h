/*
 * wash_cycle.h
 *
 * Created: 1/31/2024 8:33:43 AM
 *  Author: Omar Mostafa
 
		Program Goal: The goal of this file is to define the necessary bits, values, and functions.
 */ 
 


#ifndef WASH_CYCLE_H_
#define WASH_CYCLE_H_

#define F_CPU 16000000UL

#include <avr/io.h>
#include <util/delay.h>


//initalize all teh different functions that are to be used
void Warm_fill(void);

void Cold_fill(void);

void Hot_fill(void);

void agitation(uint16_t times);

void draining(void);

void rinse(void);

void donso(void);

//define Input variables
#define Cold 0x02
#define Warm 0x04
#define Hot 0x08

//define indicator variables
#define ColdLED 0x08
#define HotLED 0x10
#define FillLED 0x40
#define DoneLED 0x80
#define AgiLED 0x04
#define SpinLED 0x02
#define DrainLED 0x01
#define DoorLED 0x20

//define input range
#define Start (PINA & 0x01)
#define Door_open (PINA & 0x10)
#define TempSelect (PINA & 0x0E)
#define Indicator (PORTC)
#define Machine (PORTK)

//definining the amount of values in each array
extern uint8_t Wave[4];


#endif /* WASH_CYCLE_H_ */