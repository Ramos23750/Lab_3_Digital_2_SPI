/*
 * ADC.c
 *
 * Created: 2/3/2026
 *  Author: Diego Alejandro Ramos Rodas
 */ 
#define F_CPU 16000000UL
#include <avr/io.h>
#include <stdint.h>

void init_ADC(void){
	 ADMUX = (1<<REFS0);
	 // Habilitamos el ADC
	 ADCSRA = (1<<ADEN) | (1<<ADPS2) | (1<<ADPS1) | (1<<ADPS0);
}

uint16_t leer_ADC(uint8_t canal)
{
	// inicio de conversión
	ADMUX = (ADMUX & 0xF8) | (canal & 0x07);
	ADCSRA |= (1<<ADSC);
	// fin de conversión
	while (ADCSRA & (1<<ADSC));
	// lectura del resultado
	return ADCH;
}