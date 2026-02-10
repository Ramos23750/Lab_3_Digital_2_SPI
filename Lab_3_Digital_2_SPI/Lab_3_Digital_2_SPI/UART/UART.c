/*
 * UART.c
 *
 * Created: 2/3/2026 12:00:22 AM
 *  Author: diegu
 */ 
#define F_CPU 16000000UL
#include <avr/io.h>
#include <avr/interrupt.h>
#include <util/delay.h>
#include "UART.h"
//Inicializar la comunicacion
void init_UART(){

	UCSR0A = 0;
	UCSR0B |= (1 << RXCIE0) | (1 << RXEN0) | (1 << TXEN0);
	UCSR0C |= (1 << UCSZ01) | (1 << UCSZ00);
	UBRR0 = 103; //Calculado con el ejemplo
	
}
//Funcion para envio de caracteres
void wchar(char carac){
	while (!((UCSR0A & (1 << UDRE0))));
	UDR0 = carac;
}
void wstring(char* massaje){
	for (uint8_t i =0; massaje[i] != '\0';i++)
	{
		wchar(massaje[i]);
	}
}