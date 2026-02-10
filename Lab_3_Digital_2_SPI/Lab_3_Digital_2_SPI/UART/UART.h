/*
 * UART.h
 *
 * Created: 2/3/2026 12:00:08 AM
 *  Author: diegu
 */ 
//#define F_CPU 16000000UL
#include <avr/io.h>
#include <avr/interrupt.h>
#include <util/delay.h>


#ifndef UART_H_
#define UART_H_

void init_UART(void);
void wchar(char c);
void wstring(char *a);


#endif /* UART_H_ */