/*
 * Nombre de archivo: Lab_3_Digital_2_SPI.c
 * Práctica #3 : Comunicación SPI
 * Curso: Electronica Digital 2
 * Created: 2/2/2026 11:35:00 PM
 * Author : Diego Alejandro Ramos Rodas
 */ 
/************************Libreries***************************/
#define F_CPU 16000000 
#include <avr/io.h>
#include <util/delay.h> 
#include <avr/interrupt.h> 
#include <stdlib.h>
#include <stdio.h>
//Librerias locales
#include "UART/UART.h"
#include "SPI/SPI.h"
/************************Variables***************************/
uint8_t valor_SPI = 0;
uint8_t pote = 0;
uint8_t adc_1 = 0;
uint8_t adc_2 = 0;
uint8_t flag = 0;
char ADC1[6];
char ADC2[6];
uint8_t TH = 10;
uint8_t leds = 0;
uint8_t bandera = 0;
/*******************Function prototype***********************/
void refresh_PORT(uint8_t val);
/***********************Main Loop****************************/
int main(void)
{
	cli();
	//Setear salidas
	DDRD |= (1 << DDD2) | (1 << DDD3) | (1 << DDD4) | (1 << DDD5) | (1 << DDD6) | (1 << DDD7);
	DDRB |= (1 << DDB0) | (1 << DDB1);
	DDRC |= (1 << DDC5);
	//SS para slave 1
	PORTC |= (1 << PORTC5);
	PORTB |= (1 << PORTB2);
	//Setear entradas (ADC)
	DDRC &= ~((1 << DDC0) | (1 << DDC1));
	//Limpiar puertos
	PORTD &= ~((1 << PORTD2) | (1 << PORTD3) | (1 << PORTD4) | (1 << PORTD5) | (1 << PORTD6) | (1 << PORTD7));
	PORTB &= ~((1 << PORTB0) | (1 << PORTB1));
	//Configurar el SPI
	SPI_init(SPI_master,SPI_data_order_LSB, SPI_MODE_1, SPI_f_osc_div_32);
	//Iniciar librerias
	init_UART();
	sei();
	//Menu inicial en la terminal
	wstring(" ------------------ Ingrese una opcion del menu (solo el numero):\n1. Leer valores de potenciometros\n2. Mandar valor a leds\n");
	while (1) 
    {
		if (flag == 1)
		{
			PORTC &= ~(1<< PORTC5); //SS --> 0
			PORTB &= ~(1 << PORTB2);
			SPI_write('1');
			//Leer datos enviados por SLAVE
			adc_1 = SPI_read();
			wstring("Potenciometro no.1: \n");
			itoa(adc_1,ADC1,10);
			wstring(ADC1);
			wstring("\n\n");
			PORTC |= (1 << PORTC5); //SS --> 1
			PORTB |= (1 << PORTB2);
			_delay_ms(250);
			PORTC &= ~(1 << PORTC5); //SS --> 0
			PORTB &= ~(1 << PORTB2);
			SPI_write('2');
			adc_2 = SPI_read();
			wstring("Potenciometro no.2: \n");
			itoa(adc_2,ADC2,10);
			wstring(ADC2);
			wstring("\n\n");
			PORTC |= (1 << PORTC5); //SS --> 1
			PORTB |= (1 << PORTB2);
			flag = 0;
			_delay_ms(250);
		}
		if (flag == 2)
		{
			PORTC &= ~(1 << PORTC5); //SS --> 0
			PORTB &= ~(1 << PORTB2);
			SPI_write(leds);
			refresh_PORT(leds);
			PORTC |= (1 << PORTC5); //SS --> 1
			PORTB |= (1 << PORTB2);
			_delay_ms(250);
			PORTC &= ~(1 << PORTC5); //SS --> 0
			PORTB &= ~(1 << PORTB2);
		}
    }
}
/*****************Non-interrupt routines*********************/
void refresh_PORT(uint8_t val)
{	
	// 0b 1000 0000
	if (val & 128) PORTB |= (1 << PORTB1);
	else PORTB &= ~(1 << PORTB1);
	//0b 0100 0000
	if (val & 64) PORTB |= (1 << PORTB0);
	else PORTB &= ~(1 << PORTB0);
	//0b 0010 0000
	if (val & 32) PORTD |= (1 << PORTD7);
	else PORTD &= ~(1 << PORTD7);
	//0b 0001 0000
	if (val & 16) PORTD |= (1 << PORTD6);
	else PORTD &= ~(1 << PORTD6);
	//0b 0000 1000
	if (val & 8) PORTD |= (1 << PORTD5);
	else PORTD &= ~(1 << PORTD5);
	//0b 0000 0100
	if (val & 4) PORTD |= (1 << PORTD4);
	else PORTD &= ~(1 << PORTD4);
	//0b 0000 0010
	if (val & 2) PORTD |= (1 << PORTD3);
	else PORTD &= ~(1 << PORTD3);
	//0b 0000 0001
	if (val & 1) PORTD |= (1 << PORTD2);
	else PORTD &= ~(1 << PORTD2);
}
/********************Interrupt routines**********************/
ISR(USART_RX_vect)
{
	char dato = UDR0;
	if (bandera == 1)
	{
		flag = 2;
		bandera = 0;
		leds = atoi(dato);
		wstring(" ------------------ Ingrese una opcion del menu (solo el numero):\n1. Leer valores de potenciometros\n2. Mandar valor a leds\n");

	}
	else if (dato == 0x31)
	{
		flag = 1;
		wstring(" ------------------ Ingrese una opcion del menu (solo el numero):\n1. Leer valores de potenciometros\n2. Mandar valor a leds\n");
	}
	else if (dato == 0x32)
	{
		bandera = 1;
		wstring("Ingresar valor para mostrar en leds");
	}
	else
	{
		wstring("VALOR ERRONEO\n\n");
		wstring(" ------------------ Ingrese una opcion del menu (solo el numero):\n1. Leer valores de potenciometros\n2. Mandar valor a leds\n");
	}	
}
