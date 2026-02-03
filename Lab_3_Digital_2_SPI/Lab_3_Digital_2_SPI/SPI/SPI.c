/*
 * Created: 2/2/2026 11:43:19 PM
 * Nombre de archivo: SPI.c
 * Práctica #3 : Comunicación SPI
 * Curso: Electronica Digital 2
 * Created: 2/2/2026 11:35:00 PM
 * Author : Diego Alejandro Ramos Rodas
 * Description: Libreria para inicializar comunicacion SPI
 */ 
#define F_CPU 16000000UL
#include <avr/io.h>
#include <avr/interrupt.h>
#include <util/delay.h>
#include "SPI.h"