//***********************************************************************
//*  CONFIGURACION DEL PIC 18F4550
//***********************************************************************

#ifndef DCON_PIC_CONF_H
#define	DCON_PIC_CONF_H

#ifdef	__cplusplus
extern "C" {
#endif

//Tiempos:
//-- 48MHz -> PLLDIV: 48 / 12 -> CPUDIV: 96 / 3 -> ClockCPU = 32MHz
//-- USART: Baud = 32e6 / [16 * (spbrg + 1)]
//--   con spbrg =  16 se tiene 117647 Baud / 115200

#pragma config PLLDIV = 12	   //-- 48MHz / 12 = 4MHz -> 96MHz
#pragma config CPUDIV = OSC2_PLL3  //-- 96MHz / 3 = 32MHz

//-- Fuente de reloj para USB procedente de los 96MHz PLL div. por 2
#pragma config USBDIV = 2

#pragma config FOSC =  HSPLL_HS  //-- HS oscillator, PLL enabled, HS used b USB
#pragma config FCMEN = OFF       //-- Fail-Safe Clock monitor disabled
#pragma config IESO  = OFF	 //-- Oscillator Switchover mode disabled
#pragma config PWRT  = OFF	 //-- Power up enable/disable

//-- Brown-out Reset activado en hardware, SBOREN is disabled
#pragma config BOR   = ON

#pragma config BORV  = 0     //-- Brown-out Voltage bits
#pragma config VREGEN = OFF  //-- USB Voltage Regulator Enable bit-> Disabled
#pragma config WDT = ON	     //-- HW disabled- SW Controlled
#pragma config WDTPS = 256   //-- Watchdog Timer Postscale Select bits. 1:32768
#pragma config MCLRE = OFF   //-- RE3 input pin enabled; MCLR disabled
#pragma config CCP2MX = ON   //-- CCP2 input/output multiplexado por RC1
#pragma config LPT1OSC = OFF //-- Timer 1 configured as digital I/O on Reset

//-- PORT<4:0> pins are configured as digital I/O on Reset
#pragma config PBADEN = OFF
#pragma config STVREN = ON  //-- Stack full/underflow will cause Reset
#pragma config LVP = OFF    //-- Single-Supply ICSP enabled

//-- Instruction set extension and indexed addressing mode disabled
#pragma config XINST = OFF

//-- Background debugger disabled, RB6 and RB7 configured as general purpose I/O pins.
#pragma config DEBUG = OFF
#pragma config CP0 = OFF  //-- not code-protected
#pragma config CP1 = OFF  //-- not code-protected
#pragma config CP2 = OFF  //-- not code-protected
#pragma config CPB = OFF  //-- not code-protected
#pragma config CPD = OFF  //-- not code-protected
#pragma config WRT0 = OFF  //-- not write-protected
#pragma config WRT1 = OFF  //-- not write-protected
#pragma config WRT2 = OFF  //-- not write-protected
#pragma config WRTB = OFF  //-- not write-protected
#pragma config WRTC = OFF  //-- not write-protected
#pragma config WRTD = OFF  //-- not write-protected

//-- Not protected from table reads executed on other blocks
#pragma config EBTR0 = OFF
#pragma config EBTR1 = OFF
#pragma config EBTR2 = OFF
#pragma config EBTRB = OFF


#ifdef	__cplusplus
}
#endif

#endif	/* DCON_PIC_CONF_H */

