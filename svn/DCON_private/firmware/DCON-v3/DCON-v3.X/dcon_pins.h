//***********************************************************************
//*  ASIGNACION DE PINES EN LA TARJETA DCON
//***********************************************************************

#include <p18f4550.h>

#ifndef DCON_PINS_H
#define	DCON_PINS_H

#ifdef	__cplusplus
extern "C" {
#endif

//-- Entradas digitales DI0, DI1
#define IND0 PORTCbits.RC4	//-- Entrada digital 0  (DI0)
#define IND1 PORTCbits.RC5	//-- Entrada digital 1  (DI1)

//-- Salidas digitales
#define OUD0 PORTCbits.RC2	//-- Salida digital 0 (DO0)
#define OUD1 PORTCbits.RC1	//-- Salida digital 1  (DO1)
#define OUR0 PORTBbits.RB0	//-- Salida rele 0  (R0)
#define OUR1 PORTBbits.RB1	//-- Salida rele 1  (R1)

//-- Pines de interfaz con el conversor A/D 5410
#define ALTH PORTDbits.RD6	   //-- Latch
#define ASER PORTDbits.RD4	   //-- Entrada serie
#define ACLK PORTDbits.RD5	   //-- Reloj
#define ACLR PORTDbits.RD7	   //-- Clear
#define AFLT PORTBbits.RB2	   //-- Fault

//--- Pines de interfaz con los leds
#define LSER PORTEbits.RE0	//-- Entrada serie
#define LLTH PORTEbits.RE1	//-- Latch
#define LCLK PORTEbits.RE2	//-- Reloj

//-- Pines de comunicaciones serie (UART)
#define RX_TXp PORTCbits.RC0	//Rx/Tx=1 Envia Rx/Tx=0 Recibe.
  //-- Valores para RX_TXp
  #define RS485_ENVIAR   1
  #define RS485_ESCUCHAR 0
#define TXp PORTCbits.RC6	//Salida UART TX.
#define RXp PORTCbits.RC7	//Entrada UART RX.

//-- Configuracion de la Dcon
#define CNF0 PORTDbits.RD0	// Entrada analógica0 0: 0-5V 1: 0-20mA/4-20mA
#define CNF1 PORTDbits.RD1	// Entrada analógica1 0: 0-5V 1: 0-20mA/4-20mA
#define CNF2 PORTDbits.RD2	// Salida analógica 0: 0-20mA/4-20mA 1: 0-5V
#define CNF3 PORTDbits.RD3	// Entrada analógica 0: Termopar0 1: Analógica0
#define CNF4 PORTBbits.RB4	// Entrada analógica 1: Termopar1 1: Analógica1


#ifdef	__cplusplus
}
#endif

#endif	/* DCON_PINS_H */

