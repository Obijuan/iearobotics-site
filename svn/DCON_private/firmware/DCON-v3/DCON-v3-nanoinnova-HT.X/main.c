
//_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/
//_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/
//_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/    DCON      /_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/
//_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/   06/08/11   /_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/
//_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/
//_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/
//u:
//18F4550
//
//Tiempos:
//48MHz -> PLLDIV:48/12 -> CPUDIV:96/3 -> ClockCPU = 32MHz | USART: Baud = 32e6/[16*(spbrg+1)] con spbrg =  34 tenemos 57142Baud/57600.
//48MHz -> PLLDIV:48/12 -> CPUDIV:96/3 -> ClockCPU = 32MHz | USART: Baud = 32e6/[16*(spbrg+1)] con spbrg =  16 tenemos 117647Baud/115200.
//Bits de configuración:
//PLLDIV 	= 12
//CPUDIV 	= OSC2_PLL3
//USBDIV 	=  96 MHz PLL div. 2
//FOSC 		=  HS+PLL, USB-HS
//FCMEN  	=  OFF
//IESO	 	=  OFF
//PWRT	 	=  OFF
//BOR	 		=  ON
//BORV	 	=  2.0V
//VREGEN 	=  OFF
//WDT 	 	=  OFF
//WDTPS  	=  32768
//MCLR   	=  OFF
//CCP2MX 	=  ON
//LPT1OSC	=  OFF
//STVREN 	=  ON
//LPV 	 	=  ON
//XINST  	=  OFF
//
//Tramas:      : dd f aa vvvv			10
//
//dd: 	dirección de dispositivo.
//f: 	función 3_lectura, 6_escritura.
//aa:	dirección de comienzo.
//vvvv: valor, dato.
// 
//Mapeado:
//Virtual|Real
//0x0000 = 0x0000 + 0x0001	DIRC	Dirección de red.
//0x0001 = 0x0002 + 0x0003	DINS	Entradas Digitales. ::: X_X_DI1_DIO
//0x0002 = 0x0004 + 0x0005	AIN0	Entrada Analógica0.
//0x0003 = 0x0006 + 0x0007	AIN1	Entrada Analógica1.
//0x0004 = 0x0008 + 0x0009	DOUS	Salidas Digitales (transistor y relay) ::: XXXX__XXXX__XXXX__R1R0T1T0.
//0x0005 = 0x000A + 0x000B	AOUT	Salida Analógica.
//0x0006 = 0x000C + 0x000D	PWM0	PWM de salida transistor 0.
//0x0007 = 0x000E + 0x000F	PWM1	PWM de salida transistor 1.
//0x0008 = 0x0010 + 0x0011	COND	Configuración digital 0: Digital normal, 1: Digital PWM ::: XXXX_XXXX__XXXX__XXDO1DO0.
//0x0009 = 0x0012 + 0x0013	CONA	Configuración analógicas 0:100%, 1:10%, 2:20%,...9:90%__0: 0-20mA, 1:4-20mA, 2:0-5V, 3: Termopar (solo para entradas) ::: M_AOUT_AIN1_AIN0.
//0x000A = 0x0014 + 0x0015	CPID	Configuración PID. 0: No lazo 1: PID (AIN0, AOUT) 2: PID (AIN1, AOUT) 3: PID (AIN0, PWM0) 4: PID (AIN1, PWM0) 5: PID (AIN0, PWM1) 6: PID (AIN1, PWM1)
//0x000B = 0x0016 + 0x0017 PPID	Variable Proporcional P.
//0x000C = 0x0018 + 0x0019 IPID	Variable Integral I.
//0x000D = 0x001A + 0x001B DPID	Variable Derivativa D.
//0x000E = 0x001C + 0x001D SPLC	Set Point lazo de Control.
//0x000F = 0x001E + 0x001F UAA0	Umbral alarma analog0.
//0x0010 = 0x0020 + 0x0021 UAA1	Umbral alarma analog1.
//0x0011 = 0x0022 + 0x0023 CIAL	Config In Alarms: 0: No control alarmas, 1: Umbral/Logica +, 2: Umbral/Logica - ::: AI1_AI0_DI1_DI0
//0x0012 = 0x0024 + 0x0025 COAL	Config Out Alarms: 0: Desactiva todos OUTs, 1: Desactiva todos OUTs salvo T0, 2: Desactiva todos OUTs salvo T1, 3: Desactiva todos OUTs salvo R0, 4: Desactiva todos OUTs salvo R1 :::  AAI1_AAI0_ADI1_ADI0
//0x0013 = 0x0026 + 0x0027 VIDA	Periodo de muestreo.
//0x0014 = 0x0028 + 0x0029 ALMO	Alarma|Modo 0: No alarma, 1: 2: 3: 4: Alarma I0, I1, A0, A1 | 0:Modo STOP, 1: Modo RUN ::: X_X_A_M


#include <p18f4550.h>
#include <timers.h>
#include <pwm.h>
#include <adc.h>
#include <delays.h>
#include <plib/usart.h>
//#include <eep.h>
#include <stdlib.h>

#define IND0  	PORTCbits.RC4	//Entrada digital0.
#define IND1  	PORTCbits.RC5	//Entrada digital1.
//#define INT0  	PORTAbits.RA0	//Entrada termopar0.
//#define INA0   PORTAbits.RA1	//Entrada analógica0.
//#define INT1  	PORTAbits.RA2	//Entrada termopar1.
//#define INA1 	PORTAbits.RA3	//Entrada analógica1.
#define OUD0   PORTCbits.RC2	//Salida digital0.
#define OUD1   PORTCbits.RC1	//Salida digital1.
#define OUR0   PORTBbits.RB0	//Salida relé0.
#define OUR1   PORTBbits.RB1	//Salida relé1.
#define LSER   PORTEbits.RE0	//Led serie.
#define LLTH  	PORTEbits.RE1	//Led latch.
#define LCLK   PORTEbits.RE2	//Led clock.
#define RX_TXp PORTCbits.RC0	//Rx/Tx=1 Envia Rx/Tx=0 Recibe.
#define TXp    PORTCbits.RC6	//Salida UART TX.
#define RXp    PORTCbits.RC7	//Entrada UART RX.
#define ASER 	PORTDbits.RD4	//Salida Analógica serie.
#define ACLK	PORTDbits.RD5	//Salida Analógica clock.
#define ALTH  	PORTDbits.RD6	//Salida Analógica latch.
#define ACLR  	PORTDbits.RD7	//Salida Analógica clear.
#define AFLT  	PORTBbits.RB2	//Salida Analógica fault.
#define CNF0  	PORTDbits.RD0	//Configuraión0. Entrada analógica0 0: 0-5V 1: 0-20mA/4-20mA
#define CNF1  	PORTDbits.RD1	//Configuración1. Entrada analógica1 0: 0-5V 1: 0-20mA/4-20mA
#define CNF2  	PORTDbits.RD2	//Configuración2. Salida analógica 0: 0-20mA/4-20mA 1: 0-5V
#define CNF3  	PORTDbits.RD3	//Configuración3. Entrada analógica 0: Termopar0 1: Analógica0
#define CNF4  	PORTBbits.RB4	//Configuración4. Entrada analógica 1: Termopar1 1: Analógica1
#define VIDA  	PORTBbits.RB5	//Señal de vida.
#define TAMBUFF	10				//Tamaño máximo buffer trama RX, TX sin contar con el bloque de datos.
#define DIRECINI	 3				//Dirección del equipo por defecto.


#pragma config PLLDIV 	=  12				//48MHz/12=4MHz.->96MHz.
#pragma config CPUDIV 	=  OSC2_PLL3	//96MHz/3=32MHz.
#pragma config USBDIV 	=  2				//Fuente de reloj para USB procedente de los 96MHz PLL div. por 2.
#pragma config FOSC 		=  HSPLL_HS 	//HS oscillator, PLL enabled, HS used b USB.
#pragma config FCMEN  	=  OFF			//Fail-Safe Clock monitor disabled.
#pragma config IESO	 	=  OFF			//Oscillator Switchover mode disabled.
#pragma config PWRT	 	=  OFF			//Power up enable/disable.
#pragma config BOR		=  ON				//Brown-out Reset activado en hardware, SBOREN is disabled.
#pragma config BORV	 	=  0				//Brown-out Voltage bits.
#pragma config VREGEN 	=  OFF			//USB Voltage Regulator Enable bit-> Disabled.
#pragma config WDT 	 	=  ON				//HW disabled- SW Controlled.
#pragma config WDTPS  	=  256//32768	//Watchdog Timer Postscale Select bits. 1:32768
#pragma config MCLRE   	=  OFF			//RE3 input pin enabled; MCLR disabled.
#pragma config CCP2MX 	=  ON				//CCP2 input/output multiplexado por RC1.
#pragma config LPT1OSC	=  OFF			//Timer 1 configured as digital I/O on Reset.
#pragma config PBADEN	=  OFF			//PORT<4:0> pins are configured as digital I/O on Reset.
#pragma config STVREN 	=  ON				//Stack full/underflow will cause Reset.
#pragma config LVP 	 	=  OFF			//Single-Supply ICSP enabled.
#pragma config XINST  	=  OFF			//Instruction set extension and indexed addressing mode disabled.
#pragma config DEBUG  	=  OFF			//Background debugger disabled, RB6 and RB7 configured as general purpose I/O pins.
#pragma config CP0 		=  OFF			//not code-protected.
#pragma config CP1		=  OFF			//not code-protected.
#pragma config CP2		=  OFF			//not code-protected.
#pragma config CPB 		=  OFF			//not code-protected.
#pragma config CPD 		=  OFF			//not code-protected.
#pragma config WRT0		=  OFF			//not write-protected.
#pragma config WRT1		=  OFF			//not write-protected.
#pragma config WRT2		=  OFF			//not write-protected.
#pragma config WRTB		=  OFF			//not write-protected.
#pragma config WRTC		=  OFF			//not write-protected.
#pragma config WRTD		=  OFF			//not write-protected.
#pragma config EBTR0		=  OFF			//not protected from table reads executed on other blocks.
#pragma config EBTR1		=  OFF			//not protected from table reads executed on other blocks.
#pragma config EBTR2		=  OFF			//not protected from table reads executed on other blocks.
#pragma config EBTRB		=  OFF			//not protected from table reads executed on other blocks.


unsigned char dous=0;					//Salidas digitales__comodín.
unsigned int aout=0;						//Salida analógica.
unsigned int cona=0x8131;				//Configuración analógicas, AOUT_4_20mA AIN1_Termopar AIN0_4_20mA.
unsigned int pwm0;						//Valor del PWM0;
unsigned int pwm1;						//Valor del PWM1;
unsigned int ain0=0;						//Valor entrada analógia 0.
unsigned int ain1=0;						//Valor entrada analógia 1.

//PID
int e0=0;									//Error 0 para lazo PID.
int e1=0;									//Error 1 para lazo PID.
int e2=0;									//Error 2 para lazo PID.
long int y=0;										//Salida de lazo PID.
unsigned char p=0;									//Parametro P lazo.
unsigned char i=0;									//Parametro I lazo.
unsigned char d=0;									//Parametro D lazo.
int sp=0;									//SetPoint lazo.

unsigned int uaa0=0;						//Umbral alarma analog0
unsigned int uaa1=0;						//Umbral alarma analog1
unsigned int cial=0;						//Configuración alarma entradas.
unsigned int coal=0;						//Configuración alarma salidas.
unsigned char tvida = 127;				//Periodo muestreo.
unsigned int contar=0;
unsigned char almo=1;					//Alarma|Modo 0: No alarma, 1: 2: 3: 4: Alarma I0, I1, A0, A1 | 0:Modo STOP, 1: Modo RUN ::: X_X_A_M
unsigned char direc=DIRECINI;			//Dirección del equipo en RAM.
unsigned char b_recib=0;				//Bytes recibidos para cuando vamos llenando bufferTX.

unsigned char cond=0;					//Configuración digital 0: Digital normal, 1: Digital PWM ::: XXXX__xxDO1DO0.
unsigned char cpid=0;					//Configuración PID. 0: No lazo 1: PID (AIN0, AOUT) 2: PID (AIN1, AOUT) 3: PID (AIN0, PWM0) 4: PID (AIN1, PWM0) 5: PID (AIN0, PWM1) 6: PID (AIN1, PWM1)
unsigned char actualiza=3;				//Actualización de salidas. 4: Actualiza Actividad PID 3: inicializa, 2: Cambio valor, 1: cambio configuración, 0: valores ya actualizados.
unsigned char ok=1;						//Flag: 0/1 Trama RX ha/no ha comenzado ':'.


unsigned char bufferRX_TX[TAMBUFF];	//Buffer de recepción_Envío de trama.OJO!, pisa byte siguiente.Declarar el último.

static unsigned int rueda=1;

//**************************************************************************
//------------- FUNCIONES DE CONVERSION DE DATOS ----------
//**************************************************************************


//-----------------------------------------------------------------------
//--  Convertir un numero binario (entre 0 - 15) a su digito ascii
//--  hexadecimal correspondiente
//--  Ej.  10 --> 'A'
//--  Ej.  9 ---> '9'
//--  Ej.  15 --> 'F'
//-----------------------------------------------------------------------
unsigned char bin2hex1(unsigned char bin)
{
  //-- Capar el numero. Quedarse solo con los 4 bits de menor peso
  //-- Ahora bin es un numero entre 0 - 15
  bin = bin & 0xF;

  if (bin <= 9)
      return bin + '0';
  else
      return bin -10 + 'A';

}

//----------------------------------------------------------------------
//-- Convertir un numero binario de 16 bits a una cadena de 4 digitos
//-- ascii hexadecimales
//--  Ej.  0xABCD ---> "ABCD"
//--  Ej.  0x123F ---> "123F"
//-----------------------------------------------------------------------
void bin2hex4(unsigned int bin, unsigned char *hex)
{
  unsigned char i;

  for (i = 0; i < 4; i++) {
    hex[3-i] = bin2hex1(bin & 0x000F);
    bin = bin >> 4;
  }

}

//--------------------------------------------------------------------
//-- Convertir un digito ascii hexadecimal a binario
//--   Ej.  'A' --> 10
//--------------------------------------------------------------------
unsigned char hex2bin(unsigned char dig)
{
    if (dig>='0' && dig<='9')
      return dig-'0';

    if (dig>='A' && dig<='F')
      return dig-'A'+10;

    //-- Digito invalido. Aqui no deberia llegar
    return 0xFF;
}

//-------------------------------------------------------------------------
//-- Convertir una cadena ASCII hexadecimal de 2 DIGITOS
//-- en un numero binario de 8 bits
//--  Ej.  "FF" --> 0xFF
//--  Ej.  "08" --> 0x08
//-------------------------------------------------------------------------
unsigned char ascii2bin(unsigned char num[])
{
  return hex2bin(num[0]) << 4 | hex2bin(num[1]);
}


//--------------------------------------------------------------------
//-- Convertir una cadena ASCII hexadecimal de 4 DIGITOS en un numero
//-- binario de 16 bits
//--
//--  Ej.  "ABCD" --> 0xABCD
//--  Eu.  "01FF" --> 0x01FF
//--------------------------------------------------------------------
unsigned int ascii2int(unsigned char num[])
{
  return hex2bin(num[0]) << 12 |
         hex2bin(num[1]) << 8  |
         hex2bin(num[2]) << 4  |
         hex2bin(num[3]);
}

//*********************************************************************
//-----   FUNCIONES DE LECTURA DE BITS                            -----
//*********************************************************************


//------------------------------------------------------------------------
// Retorna el valor del digito hexadecimal indicado (4 bits)
// Ej.  valcar(0xABCD, 0) = D
//      valcar(0xABCD, 1) = C
//      valcar(0xABCD, 2) = B
//      valcar(0xABCD, 3) = A
//--
//-- ENTRADAS:
//--    valor: Numero de 16 bits el que extraer el caracter (4 bits)
//--    ncar:  Numero de caracter (0, 1, 2, 3)
//-------------------------------------------------------------------------
unsigned char valcar(unsigned int valor, char ncar)
{
  //-- Cada caracter son 4 bits. Hay que rotar ncar*4 bits a la derecha
  //-- para obtener el caracter en los 4 bits menos significativos
  ncar = ncar << 2;  //-- Multiplicar por 4

  //-- Rotar a la derecha, truncar y devolver el caracter
  return (valor >> ncar) & 0x000F;
}

//--------------------------------------------------------------------
//-- Devolver el valor del bit indicado
//--  Ej. valbit(0x08, 3) = 1
//--  Ej. valbit(0x08, 2) = 0
//--
//-- ENTRADAS:
//--    valor:  Numero de 8 bits
//--    nbit :  Numero del bit (0, 1, 2, 3, 4, 5, 6, 7)
//---------------------------------------------------------------------
unsigned char valbit(unsigned char valor, char nbit)
{
  //-- Rotar el valor nbits hacia la derecha para dejar el bit
  //-- seleccionado en la posicion menos significativa
  //-- Poner todos los bits a 0 salvo el de menor peso
  return (valor >> nbit) & 0x01;
}


//**************************************************************************
//----------   FUNCIONES PARA EL PUERTO SERIE ----------------------------
//**************************************************************************

//------------------------------------------------------------
//--  Transmitir un caracter por el puerto serie
//------------------------------------------------------------
void serial_write(char car)
{
   while (BusyUSART());   //-- Esperar a que transmisor este listo
   TXREG = car;		        //-- Enviar caracter.
}


//***************************************************************************
//-----  FUNCIONES DE ACCESO A LOS RECURSOS DE LA DCON / PIC
//***************************************************************************



/*----------------------------------------------------------------------------
 * Temporizacion. Devuelve 1 cuando ha transcurrido un ciclo. Al comienzo
 * del ciclo es cuando se gestionan las entradas/salidas y PID
 *---------------------------------------------------------------------------*/
char vida(void)
{
  //-- Ha finalizado un ciclo
  if(contar==(int)tvida*60 || contar==0) {
    contar=1;
    return 1;
  }

  //-- Estamos en el ciclo actual
  contar++;
  return 0;
}


//_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/
//INICIALMEM(): Actualiza valores en RAM para realizar medida.
//_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/
int inicialmem(void)
{
direc=256*Read_b_eep(0x0000)+Read_b_eep(0x0001);	//Obtiene dirección de coms.
if(direc>254)													//Si no se ha configurado nunca el equipo.
	{
	direc=DIRECINI;											//Dirección de equipo por defecto.
	dous = 0;													//Salidas digitales.
	aout = 0;													//Salida analógica.
	pwm0 = 0;													//PWM0.
	pwm1 = 0;													//PWM1.
	cond = 0;													//Configuración digitales.
	cona = 0x8131;												//Configuración analógicas, 4-20mA_termopar_4-20mA.
	cpid = 0;													//Configuración pid.
	p	  = 0;													//Valor P lazo de control.
	i	  = 0;													//Valor I lazo de control.
	d    = 0;													//Valor D lazo de control.
	sp   = 0;													//SetPoint.
	uaa0 = 0x0400;												//Parámetro I lazo control.
	uaa1 = 0x0400;												//Parámetro D lazo control.
	cial = 0;													//Configuración alarma entradas.
	coal = 0;													//Configuración alarma salidas.
	tvida = 0x1F40;											//Periodo muestreo.
	almo = 0x0001;												//Modo Run sin alarmas.
	Write_b_eep (0x0000, 0);Busy_eep ();				//Dirección del equipo
	Write_b_eep (0x0001,direc);Busy_eep ();
	Write_b_eep (0x0010, 0);Busy_eep ();				//Configuración Digitales.
	Write_b_eep (0x0011, 0);Busy_eep ();				//por defecto 0000
	Write_b_eep (0x0012, cona/256);Busy_eep ();			//Configuración Analógicas. 40%
	Write_b_eep (0x0013, cona);Busy_eep ();			//por defecto aout_4-20_an1_termopar an0_4_20
	Write_b_eep (0X0014, 0);Busy_eep ();				//Configuración de lazo.
	Write_b_eep (0x0015, 0);Busy_eep ();				//por defecto 0000, no hay lazo.
	Write_b_eep (0X0016, 0);Busy_eep ();				//Valor parámetro P.
	Write_b_eep (0x0017, 0);Busy_eep ();				//por defecto 0.
	Write_b_eep (0X0018, 0);Busy_eep ();				//Valor parámetro I.
	Write_b_eep (0x0019, 0);Busy_eep ();				//por defecto 0.
	Write_b_eep (0x001A, 0);Busy_eep ();				//Valor parámetro D.
	Write_b_eep (0x001B, 0);Busy_eep ();				//por defecto 0.
//	Write_b_eep (0x001C, 0);Busy_eep ();				//Valor SetPoint
//	Write_b_eep (0x001D, 0);Busy_eep ();				//por defecto 0.
	Write_b_eep (0x001E, 4);Busy_eep ();            //Umbral alarma analog0
	Write_b_eep (0x001F, 0);Busy_eep ();				//por defecto 1024, no hay alarma.
	Write_b_eep (0x0020, 4);Busy_eep ();            //Umbral alarma analog1
	Write_b_eep (0x0021, 0);Busy_eep ();				//por defecto 1024, no hay alarma.
	Write_b_eep (0x0022, 0);Busy_eep ();            //CIAL
	Write_b_eep (0x0023, 0);Busy_eep ();				//por defecto no hay control de alarmas.
	Write_b_eep (0x0024, 0);Busy_eep ();            //COAL
	Write_b_eep (0x0025, 0);Busy_eep ();				//por defecto desactiva todas las salidas.
	Write_b_eep (0x0026, 0x1F);Busy_eep ();         //VIDA
	Write_b_eep (0x0027, 0x40);Busy_eep ();			//Periodo de muestreo/vida, por defecto 8000.
	Write_b_eep (0x0028, 0);Busy_eep ();            //Alarma, Modo
	Write_b_eep (0x0029, 1);Busy_eep ();				//por defecto modo RUN.
	}
else
   {
	dous = 0;														//Salidas digitales.
	aout = 0;														//Salida analógica.
	pwm0 = 0;														//PWM0.
	pwm1 = 0;														//PWM1.
	cond = 256*Read_b_eep(0x0010)+Read_b_eep(0x0011);	//Configuración digitales.
	cona = 256*Read_b_eep(0x0012)+Read_b_eep(0x0013);	//Configuración analógicas.
	cpid = 256*Read_b_eep(0x0014)+Read_b_eep(0x0015);	//Configuración pid.
	p	  = 256*Read_b_eep(0x0016)+Read_b_eep(0x0017);	//Valor P lazo de control.
	i	  = 256*Read_b_eep(0x0018)+Read_b_eep(0x0019);	//Valor I lazo de control.
	d    = 256*Read_b_eep(0x001A)+Read_b_eep(0x001B);	//Valor D lazo de control.
	sp   = 0;														//Set Point lazo PID.
	uaa0 = 256*Read_b_eep(0x001E)+Read_b_eep(0x001F);	//Umbral de alarma analog0.
	uaa1 = 256*Read_b_eep(0x0020)+Read_b_eep(0x0021);	//Umbral de alarma analog1.
	cial = 256*Read_b_eep(0x0022)+Read_b_eep(0x0023);	//Configuración Entradas Alarmas.
	coal = 256*Read_b_eep(0x0024)+Read_b_eep(0x0025);	//Configuración Salidas Alarmas.
	tvida = 256*Read_b_eep(0x0026)+Read_b_eep(0x0027);	//Periodo de muestreo.
	almo = 256*Read_b_eep(0x0028)+Read_b_eep(0x0029);	//Alarma/Modo.
	}
}


//_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/
//A2D(): Lectura de entradas analógicas: ch0: termopar0, ch1: termopar1, ch2: analog0, ch3: analog1.
//_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/
unsigned int A2D(char canal)
{
ADCON1 = 0B00001101; 	//<(* ??? *)>\\			//CH0, CH1, CH2 y CH3.

if(canal==0)							//Canal 0 usado entrada por ADC.
SetChanADC(ADC_CH0);					//Señal termopar 0.
else if (canal==1)					//Canal 1 usado entrada por ADC.
SetChanADC(ADC_CH1);					//Señal analógica 0.
else if (canal==2)					//Canal 2 usado entrada por ADC.
SetChanADC(ADC_CH2);					//Señal termopar 1.
else if (canal==3)					//Canal 3 usado entrada por ADC.
SetChanADC(ADC_CH3);					//Señal analógica 1.
ConvertADC();							//Activa conversión.
while(BusyADC()){}					//Espera actualización.
return ReadADC();						//Lee y envía valor señal analógica.
}







//_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/
//ENTRADANALOG(): Lectura de entradas analógicas: ch0: termopar0, ch1: termopar1, ch2: analog0, ch3: analog1.
//_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/
unsigned int entradanalog(char canal)
{
unsigned int ajuste420;
if(canal==0)
   {
   if(valcar(cona, 0)==0 || valcar(cona, 0)==2)				//Canal 0 y entrada 0-20mA o 0-5V.
		return A2D(1);
	else if(valcar(cona, 0)==1)									//Canal 0 y entrada 4-20mA.
	   {
		ajuste420=A2D(1);
			if(ajuste420<205)
				ajuste420=0;
			else
				ajuste420=(unsigned int)(1.251*(float)(ajuste420-205));
		return ajuste420;
		}
	else if(valcar(cona, 0)==3)									//Canal 0 y entrada de termopar.
		return A2D(0);
	}
else if(canal==1)
   {
   if(valcar(cona, 1)==0 || valcar(cona, 1)==2)				//Canal 1 y entrada 0-20mA o 0-5V.
		return A2D(3);
	else if(valcar(cona, 1)==1)									//Canal 1 y entrada 4-20mA.
	   {
		ajuste420=A2D(3);
			if(ajuste420<205)
				ajuste420=0;
			else
				ajuste420=(unsigned int)(1.251*(float)(ajuste420-205));
		return ajuste420;
		}
	else if(valcar(cona, 1)==3)									//Canal 1 y entrada de termopar.
		return A2D(2);
	}
}


//_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/
//ENTRADADIGIT(): Da estado de las entradas digitales.
//_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/
unsigned char entradadigit(void)
{
/*
char decenas, unidades;
decenas=IND1;
unidades=IND0;
return (16*decenas+unidades);						//Formamos valor.
*/

unsigned char valor;

valor=IND1;
valor*=2;
valor+=IND0;

return valor;
}

//_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/
//TRAMATX: Monta trama de envío según función y dato la manda.Transmisión de l/e> : dd f aa vvvv
//_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/
void tramatx(char fun, unsigned int dato)
{
unsigned char tamTX=TAMBUFF;			//Tamaño de la trama enviada.
unsigned char cont;

Delay1KTCYx(50);

												//Tamaño trama respuesta a escritura.
if(fun=='3') {					//Tenemos petición de lectura.

  //-- Anadir el dato a la trama, a partir del la posicion 6
  bin2hex4(dato, &bufferRX_TX[6]);
}
else if(fun=='4') {
	bufferRX_TX[0]=':';
	bufferRX_TX[1]='D';
	bufferRX_TX[2]='E';
	bufferRX_TX[3]='U';
	bufferRX_TX[4]='_';
	bufferRX_TX[5]='v';
	bufferRX_TX[6]='2';
	bufferRX_TX[7]='.';
	bufferRX_TX[8]='0';
	bufferRX_TX[9]='0';
}

//-- Activar la transmision para enviar al 485
RX_TXp=1;							
Delay100TCYx(3);	//-- Esperar estabilizacion

//-- Enviar la trama de respuesta, contenida en el buffer de TX
for(cont=0;cont<tamTX; cont++) 
  serial_write(bufferRX_TX[cont]);

//-- Esperar a que se envie el ultimo caracter
while (BusyUSART());

//-- Desactivar la transmision: quedar a la escucha en el bus 485
RX_TXp=0;	

}


//_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/
//OPERA: Realiza operaciones demandadas por el maestro.
//_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/
void opera(void)
{
unsigned char dat[4], cont, dir;							//Dato nivel alto, bajo.
unsigned int dato;											//Dato de la trama.
unsigned int resto=0;										//Valor de restos para decodificar cadenas.

//-- Obtener la direccion de la DCON
dir = ascii2bin( &bufferRX_TX[4] );

if(bufferRX_TX[3]=='3')	{									//Si función = '3' (lectura)

   ADCON1 = 0B00001101; 	//<(* ??? *)>\\			//CH0, CH1, CH2 y CH3.

	switch(dir)													//En func. de direccion != respuesta
		{
		case 0x0000:{dato = direc;}						//Dirección de red.
			break;
		case 0x0001:{dato = entradadigit();}  			//Formamos valor entradas digitales.
			break;
		case 0x0002:{dato = entradanalog(0);}			//Entrada Analógica 0.
			break;
		case 0x0003:{dato = entradanalog(1);}			//Entrada Analógica 1.
			break;
		case 0x0004:{dato = dous;}							//Salidas digitales.
			break;
		case 0x0005:{dato = aout;}							//Salidas analógicas.
			break;
		case 0x0006:{dato = pwm0;}							//Valor el PWM0.
			break;
		case 0x0007:{dato = pwm1;}							//Valor el PWM1.
			break;
		case 0x0008:{dato = cond;}							//Configuración salida digital.
			break;
		case 0x0009:{dato = cona;}							//Configuración salida analógicas.
			break;
		case 0x000A:{dato = cpid;}							//Configuración lazo pid.
			break;
		case 0x000B:{dato = p;}								//Variable P.
			break;
		case 0x000C:{dato = i;}								//Variable I.
			break;
		case 0x000D:{dato = d;}								//Variable D.
			break;
		case 0x000E:{dato = sp;}							//SetPoint.
			break;
		case 0x000F:{dato = uaa0;}							//Umbral alarma entrada analógica 0.
			break;
		case 0x0010:{dato = uaa1;}							//Umbral alarma entrada analógica 1.
			break;
		case 0x0011:{dato = cial;}							//Configuración Alarma Entradas.
			break;
		case 0x0012:{dato = coal;}							//Configuración Alarma Salidas.
			break;
		case 0x0013:{dato = tvida;}						//Periodo de muestreo.
			break;
		case 0x0014:{dato = almo;}							//AlarmaModo Run/Stop.
			break;
		case 0x001A:{bufferRX_TX[3]='4';dato = 0;}	//Versión.
			break;
		default:													//Petición no válida.
			break;
		}
	tramatx(bufferRX_TX[3], dato);							//Genera y manda trama.
	}

else if(bufferRX_TX[3]=='6')								//Si función = '6' (escritura)
	{
											//Obtiene dato.
  dato = ascii2int(&bufferRX_TX[6]);

	tramatx(bufferRX_TX[3], dato);						//Genera y manda trama.

	switch(dir)													//En func. de direccion != respuesta
		{
		case 0x0000:											//Cambia dirección de comunicaciones.
			{direc=dato;}
			break;
		case 0x0004:											//Cambiar salidas digitales.
			{dous=dato;actualiza=2;}
			break;
		case 0x0005:											//Cambiar salida analógica 0.
			{aout=dato;actualiza=2;}
			break;
		case 0x0006:											//Cambiar valor PWM0.
			{pwm0=dato;actualiza=2;}
			break;
		case 0x0007:											//Cambiar valor PWM1.
			{pwm1=dato;actualiza=2;}
			break;
		case 0x0008:											//Configura salidas digitales.
			{cond=dato;actualiza=1;}
			break;
		case 0x0009:											//Configura in-outs analógicas.
			{cona=dato;actualiza=1;}
			break;
		case 0x000A:											//Configura PID.
			{cpid=dato;actualiza=4;}
			break;
		case 0x000B:											//Valor variable P.
			{p=dato;actualiza=4;}
			break;
		case 0x000C:											//Valor variable I.
			{i=dato;actualiza=4;}
			break;
		case 0x000D:											//Valor variable D.
			{d=dato;actualiza=4;}
			break;
		case 0x000E:											//Set Point.
			{sp=dato;actualiza=4;}							//Actualiza SetPoint.
			break;
		case 0x000F:											//Umbral alarma analógica 0.
			{uaa0=dato;}
			break;
		case 0x0010:											//Umbral alarma analógica 1.
			{uaa1=dato;}
			break;
		case 0x0011:											//Configuración Alarmas Entrada.
			{cial=dato;}
			break;
		case 0x0012:											//Confituración Alarmas Salida.
			{coal=dato;}
			break;
		case 0x0013:											//Periodo de muestreo.
			{tvida=dato;actualiza=4;}
			break;
		case 0x0014:											//Alarma Modo RUN/STOP.
			{almo=dato;actualiza=4;}						//Actualiza Alarma,Modo.
			break;
		default:
			break;
		}
	}

if(bufferRX_TX[3]=='6' && (dir==0x0000 || dir==0x0008 || dir==0x0009 || dir==0x000A || dir==0x000B || dir==0x000C || dir==0x000D || dir==0x000F || dir==0x0010 || dir==0x0011 || dir==0x0012 || dir==0x0013))
	{
	Write_b_eep (2*dir, dato/256);Busy_eep ();//Guarda dato en EEPROM.
	Write_b_eep (2*dir+1, dato);Busy_eep ();	//en direcciones 2*dir, 2*dir+1.
 	}

}

//_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/
//INTERRUPCIONES: Baja prioridad.
//_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/
//void low_isr(void);
//#pragma code low_vector=0x008							//Configura vector interrupción.
//void low_interrupt(void)
//{
//	_asm
//		goto low_isr
//	_endasm
//}
//#pragma code

																//Rutina Interrup. RX USART
//#pragma interruptlow low_isr
void interrupt isr(void)
{
unsigned char leo;

if(PIR1bits.RCIF)
	{
	//VIDA=1;													//LedRx
	while (BusyUSART());									//Espera bus liberado.
	leo=RCREG;												//Carga nuevo dato.
	bufferRX_TX[b_recib]=leo;							//Carga dato.
	PIR1bits.RCIF=0;										//Apaga flag de interrup.
	if(leo==':')											//Si es carácter de comienzo
		{
		ok=0;													//La trama RX va bien.
		b_recib=0;											//resetea el conteo de bytes.
		bufferRX_TX[2]=0;									//No sabemos direc. equipo.
		bufferRX_TX[1]=0;									//No sabemos direc. equipo.
		bufferRX_TX[0]=':';
		}
	else if(ok==0 &&																																		//Si trama comienza con':'
		(16*(bufferRX_TX[1]-0x30)+(bufferRX_TX[2]-0x30)==direc || 16*(bufferRX_TX[1]-0x30)+(bufferRX_TX[2]-0x30)==0) &&	//&& es su dirección o dir=0
		(b_recib==(TAMBUFF)-1 && (bufferRX_TX[3]=='3' || bufferRX_TX[3]=='6')))															//&& tam. trama corresponde
		{
		opera();												//Efectua tratamiento trama.
		ok=1;													//Nueva trama por def. no ok.
		b_recib=0;											//Vacia buffer RX.
		}
	else if(b_recib==(TAMBUFF))							//Buffer lleno y trama no ok.
		{
		ok=1;											//Nueva trama por def. no ok.
		b_recib=0;										//Conteo de bytes a 0.
		}
	b_recib++;											//Mueve índice de buffer.
	//VIDA=0;												//LedRx.
	}
}





//_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/
//MODOALARMA: Determina estado de alarmas y modos de funcionamiento. 0 no hay alarma, 1 alarma analog 0, 2 alarma analog 1, 3 modo stop
//CIAL	Config In Alarms: 0: No control alarmas, 1: Umbral/Logica +, 2: Umbral/Logica - ::: AO1_AO0_DI1_DI0
//COAL	Config Out Alarms: 0: Desactiva todos OUTs, 1: Desactiva todos OUTs salvo DO0, 2: Desactiva todos OUTs salvo DO1, 3: Desactiva todos OUTs salvo R0, 4: Desactiva todos OUTs salvo R1 :::  AAI1_AAI0_ADI1_ADI0
//_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/
char modoalarma(void)
{
if(contar==0) //El primer ciclo no detecta alarmas.
   return 0;


if(valcar(almo, 0)==1)							//Modo RUN
   {
	if((valcar(cial,0)==1 && IND0==1) || (valcar(cial,0)==2 && IND0==0))
		{
		actualiza=2;
   	almo=0x11;									//Alarma en analógica0 y modo RUN.
		if(valcar(coal,0)==0)					//Resetea todas las salidas.
			dous=0;									//Pone salidas digitales a cero.
		else if(valcar(coal,0)==1)
			dous=1;									//Activa DO0
		else if(valcar(coal,0)==2)
			dous=2;									//Activa DO1
		else if(valcar(coal,0)==3)
			dous=4;									//Activa RO0
		else if(valcar(coal,0)==4)
			dous=8;									//Activa RO1

		aout=0;
		return 1;
		}
	if((valcar(cial,1)==1 && IND1==1) || (valcar(cial,1)==2 && IND1==0))
		{
		actualiza=2;
   	almo=0x21;									//Alarma en analógica0 y modo RUN.
		if(valcar(coal,1)==0)					//Resetea todas las salidas.
			dous=0;									//Pone salidas digitales a cero.
		else if(valcar(coal,1)==1)
			dous=1;									//Activa DO0
		else if(valcar(coal,1)==2)
			dous=2;									//Activa DO1
		else if(valcar(coal,1)==3)
			dous=4;									//Activa RO0
		else if(valcar(coal,1)==4)
			dous=8;									//Activa RO1
		aout=0;										//Pone salida analógia a cero.
		return 2;
		}
	if((valcar(cial,2)==1 && ain0>=uaa0) || (valcar(cial,2)==2 && ain0<=uaa0))
		{
		actualiza=2;
   	almo=0x31;									//Alarma en analógica0 y modo RUN.
		if(valcar(coal,2)==0)					//Resetea todas las salidas.
			dous=0;									//Pone salidas digitales a cero.
		else if(valcar(coal,2)==1)
			dous=1;									//Activa DO0
		else if(valcar(coal,2)==2)
			dous=2;									//Activa DO1
		else if(valcar(coal,2)==3)
			dous=4;									//Activa RO0
		else if(valcar(coal,2)==4)
			dous=8;									//Activa RO1

		aout=0;										//Pone salida analógia a cero.
		return 3;
		}
	if((valcar(cial,3)==1 && ain1>=uaa1) || (valcar(cial,3)==2 && ain1<=uaa1))
		{
    //rueda*=2;
		actualiza=2;
   	almo=0x41;									//Alarma en analógica1 y modo RUN.
		if(valcar(coal,3)==0)					//Resetea todas las salidas.
			dous=0;									//Pone salidas digitales a cero.
		else if(valcar(coal,3)==1)
			dous=1;									//Activa DO0
		else if(valcar(coal,3)==2)
			dous=2;									//Activa DO1
		else if(valcar(coal,3)==3)
			dous=4;									//Activa RO0
		else if(valcar(coal,3)==4)
			dous=8;									//Activa RO1

		aout=0;										//Pone salida analógia a cero.
		return 4;
		}
	return 0;
	}
else
	{
	actualiza=2;
	dous=0;
	aout=0;
	almo==0; 									//Además de modo stop, ponemos las alarmas a cero.
	return 0;
	}
}


//_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/
//ACTUANALOG: Atualiza salida analógica AD5410_12bits.
//				  CLEAR:ACLR Flanco de subida pone a cero la salida... por defecto a 0.
//				  SDIN:ASER DB23_DB22_..._DB0. Actualizado en los flancos de subida de SCLK
//				  LATCH:ALTH Flanco de subida actualiza salida y mete registro relevante. Registro
//				  SCLK:ACLK Actualiza en flanco de subida.
//				  ~FAULT:AFLT Cuando hay circuito abierto o sobretemperatura	se pone a cero.
//
//				  24 bits register: DB23-DB16:Adress byte, DB15-DB0: Data-word
//				  DB23-DB16_Adress byte_ 0:NOP 1:Data register 2:Readback 85:Control Register 86:Reset register 01010110
//				  DB15-DB0__Data word->Data register (multiplicar por 16) o control register 01010101 0011000000000101 4-20mA.
//																													  01010101 0011000000000110 0-20mA.
//																													  01010101 0011000000000111 0-24mA.
//																													  01010110 0000000000000001 Reset register.
//				  Al empezar la salida está disable.
//
//				  CONTROL REGISTER
//				  actuanalog(85,12293);					//Por decto 4-20mA.
//				  actuanalog(85,12294);					//Por decto 0-20mA.
//
//				  DATA REGISTER
//				  actuanalog(1,XXX*16);						//Valor de salida. 12 bits más significativos.
//
//_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/
void actuanalog(unsigned char adressreg, unsigned int datareg)
{
unsigned char cont=0;
unsigned char lapso=10;


ALTH=0;										//Latch a Cero
ASER=0;										//Posiblemente sobre.
Delay10TCYx(lapso);						//Temporizador. 5 us. mínimo.

for(cont=0;cont<8;cont++)				//Registro de datos.
   {
	ACLK=0;									//Reloj a cero.
	Delay10TCYx(lapso);					//Temporizador.
  	ASER=adressreg%2;						//Actualiza bit serie.
	Delay10TCYx(lapso);					//Temporizador.
	ACLK=1;									//Reloj a 1.
	Delay10TCYx(2*lapso);				//Temporizador.
	adressreg/=2;							//Recorremos al siguiente bit.
	}
for(cont=0;cont<16;cont++)				//Registro de dirección.
   {
	ACLK=0;									//Reloj a cero.
	Delay10TCYx(lapso);					//Temporizador. Opcion NOP?.
	ASER=datareg%2;						//Actualiza bit serie.
	Delay10TCYx(lapso);					//Temporizador.
	ACLK=1;									//Reloj a 1.
	Delay10TCYx(2*lapso);				//Temporizador.
	datareg/=2;								//Recorremos al siguiente bit.
	}
ALTH=1;										//Latch a cero.
Delay10TCYx(lapso);						//Temporizador. Opcion NOP?.
ACLK=0;										//Reloj a cero.
}




//_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/
//ACTUALED: Atualiza salida analógica AD5410_12bits.
//				  LCLK:Reloj flanco de subida.
//				  LSER:Mandan datos serie. 1922 = 1010101010101010
//				  LTCH:Latch leds
//_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/
void actualed(unsigned int dibuled)
{
unsigned char cont=0;

LLTH=0;									//Latch a cero.
for(cont=0;cont<16;cont++)			//Registro de dirección.
   {
	LCLK=0;									//Reloj a cero.
//	Delay10TCYx(1);						//Temporizador. Opcion NOP?.
	LSER=dibuled%2;
// Delay10TCYx(1);						//Temporizador.
	LCLK=1;									//Reloj a 1.
//	Delay10TCYx(1);						//Temporizador.
	dibuled/=2;								//Recorremos al siguiente bit.
	}
LLTH=1;									//Latch a cero.
}




//_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/
//SALIDANALOG: Atualiza salida analógica.
//_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/
void salidanalog(unsigned int salida)
{
unsigned char cont;
unsigned int convert=0;

salida=salida<<2;


switch(valcar(cona, 3))													//En func. de direccion != respuesta
   {
	case 0:											//Cambia dirección de comunicaciones.
	   {salida=salida;}
	break;
	case 1:											//Cambia dirección de comunicaciones.
	   {salida=salida*1/10;}
	break;
	case 2:											//Cambia dirección de comunicaciones.
	   {salida=salida*2/10;}
	break;
	case 3:											//Cambia dirección de comunicaciones.
	   {salida=salida*3/10;}
	break;
	case 4:											//Cambia dirección de comunicaciones.
	   {salida=salida*4/10;}
	break;
	case 5:											//Cambia dirección de comunicaciones.
	   {salida=salida*5/10;}
	break;
	case 6:											//Cambia dirección de comunicaciones.
	   {salida=salida*6/10;}
	break;
	case 7:											//Cambia dirección de comunicaciones.
	   {salida=salida*7/10;}
	break;
	case 8:											//Cambia dirección de comunicaciones.
	   {salida=salida*8/10;}
	break;
	case 9:											//Cambia dirección de comunicaciones.
	   {salida=salida*9/10;}
	break;
	default:
	break;
   }

/*
if(valcar(cona, 3)==0)
salida=salida*5/10;
*/

for(cont=0;cont<12;cont++)
   {
	convert*=2;
	convert+=salida%2;
	salida/=2;
	}
actuanalog(0x80,convert);					//Salida analógica.
}


//_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/
//PID(): Genera control PID. -> u es el valor de proceso.
//_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/
unsigned int PID(unsigned int u)
{  //integral 100 veces menor que proporcional, der 10 más grande
unsigned long int c=0;

e0=sp-u;

rueda*=2;

c=p;
y=y+1000*c*(e0-e1);			   //Proporcional

c=i;
y+=c*e0;								//Integral

c=d;
y+=500*c*(e0-2*e1+e2);			//Derivativo

//uaa0=y/100000;		//Eliminar
//uaa1=e0;				//Eliminar
//pwm0=e1;				//Eliminar
//pwm1=e2;				//Eliminar

e2=e1;
e1=e0;


if(y>2000000000)
   y=2000000000;
if(y>102300000)
   return 1023;
if(y<-2000000000)
   y=-2000000000;
if(y<0)
	return 0;

return y/100000;
}



/*
//_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/
//PID(): Genera control PID. -> u es el valor de proceso.
//_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/
unsigned int PID(unsigned int u)
{
float error=0;
float acumulado=0;

//Caculate P,I,D
error = (float)sp - (float)u;

//In case of error too small then stop intergration
if(error > 1 || error<-1)
	{
	integral = integral + error;
	}
if(integral>1024)
   integral=1024;
else if(integral<-1024)
   integral=-1024;

//	derivative = (error - pre_error)/dt;

	acumulado=error - pre_error;
   acumulado=p*acumulado/100;
	y = y+(int)acumulado;   //Parte derivativa.

//	y=y*d/10;						//Parte derivativa.
//	acumulado=p*error;
//	acumulado/=10;
//	y = y+acumulado;				//Parte proporcional.

	//acumulado=i*integral/100;
	//y = y+ (int)acumulado;		 		//Parte integral.
	//y = acumulado;		 		//Parte integral.
	acumulado=i*integral/1000;
	y=y+acumulado;

//Saturation Filter
if(y > 1023)						//Valor Máximo 1023
	y = 1023;
else if(y < 0)						//Valor Mínimo 0
	y = 0;
//Update error
pre_error = error;


//Por seguridad:
if(sp==0)
  y=0;
return y;
}
*/


//_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/
//GESTAINOUT: Gestiona entradas y salidas en base a su configuración
//_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/
void gestainout()
{
unsigned int spv=0;									//Salida o valor de proceso.

	modoalarma();
	if(valbit(almo, 1)==0) 								//Si modo RUN sin alarmas.
   	{


		if(actualiza==1 || actualiza==3)				//Cambio en configuración o inicializa.
			{
			if(valbit(cond, 0)==1 )						//R1_R0_T1_T0  Transistor 0
				OpenPWM1(0xFF);  							//Abre PWM1 a frecuencia máxima.
			else
				ClosePWM1();								//Cerramos PWM1 (Formalismo).

			if(valbit(cond, 1)==1)						//R1_R0_T1_T0  Transistor 1
				OpenPWM2(0xFF);							//Abre PWM1 a frecuencia máxima.
			else
				ClosePWM2();								//Cerramos PWM1 (Formalismo).
 			if(valcar(cona, 0)==3)						//X_AOUT_AIN1_AIN0 Entrada Termopar0
				CNF3=0;										//Apaga relay de señal.
 			else if(valcar(cona, 0)<=1)				//X_AOUT_AIN1_AIN0 0-20mA, 4-20mA.
				{
				CNF3=1;										//Enciende relay de señal.
				CNF0=1;										//Mete resistencia 250Ohm.
				}
			else if(valcar(cona, 0)==2)				//X_AOUT_AIN1_AIN0 0-5V.
				{
				CNF3=1;										//Enciende relay de señal.
				CNF0=0;										//Quita resistencia 250Ohm.
				}
			if(valcar(cona, 1)==3)						//X_AOUT_AIN1_AIN0 Entrada Termopar1
				CNF4=0;										//Apaga relay de señal.
 			else if(valcar(cona, 1)<=1)				//X_AOUT_AIN1_AIN0 0-20mA, 4-20mA.
				{
				CNF4=1;										//Enciende relay de señal.
				CNF1=1;										//Mete resistencia 250Ohm.
				}
			else if(valcar(cona, 1)==2)				//X_AOUT_AIN1_AIN0 0-5V.
				{
				CNF4=1;										//Enciende relay de señal.
				CNF1=0;										//Quita resistencia 250Ohm.
				}
 			if(valcar(cona, 2)==0)						//X_AOUT_AIN1_AIN0 0-20mA.
				{
				CNF2=0;										//Salida analógica 0-20mA, desactiva paso por resistencia.
				actuanalog(0xAA,0x600C);				//Salida 0-20mA con resistencia.
				}
			else if(valcar(cona, 2)==1)				//X_AOUT_AIN1_AIN0 4-20mA.
				{
				CNF2=0;										//Salida analógica 0-20mA/420mA, desactiva paso por resistencia.
				actuanalog(0xAA,0xA00C);				//Salida 4-20mA sin resistencia.
				}
			else if(valcar(cona, 2)==2)				//X_AOUT_AIN1_AIN0 0-5V.
				{
				CNF2=1;										//Salida analógica 0-5V, activa paso por la resistencia.
				actuanalog(0xAA,0x600C);				//Salida 0-20mA con resistencia.
				}
			actualiza=2;
			}
		if(actualiza==4)							//Hay cambio en control PID.
      	{

			//y=0;  //-- La Y no se inicializa, para que conserve su valor anterior
              //-- Pregunta... como resetear entonces y????

      y = aout * 100000;

			e0=0;
			e1=0;
			e2=0;
			rueda*=8;
			actualiza=2;
			}


     //-- Leer las entradas analogicas
    ain0 = entradanalog(0);
    ain1 = entradanalog(1);

		switch(cpid)										//Mira configuración del PID.
			{
			case 0:											//No hay lazo.
			break;
			case 1:											//Cambia entrada y salida al lazo.
			{spv=entradanalog(0);aout=PID(spv);if(actualiza!=4)actualiza=2;}
			break;
			case 2:											//Cambia entrada y salida al lazo.
			{spv=entradanalog(1);aout=PID(spv);if(actualiza!=4)actualiza=2;}
			break;
			case 3:											//Cambia entrada y salida al lazo.
			{spv=entradanalog(0);pwm0=PID(spv);if(actualiza!=4)actualiza=2;}
			break;
			case 4:											//Cambia entrada y salida al lazo.
			{spv=entradanalog(1);pwm0=PID(spv);if(actualiza!=4)actualiza=2;}
			break;
			case 5:											//Cambia entrada y salida al lazo.
			{spv=entradanalog(0);pwm1=PID(spv);if(actualiza!=4)actualiza=2;}
			break;
			case 6:											//Cambia entrada y salida al lazo.
			{spv=entradanalog(1);pwm1=PID(spv);if(actualiza!=4)actualiza=2;}
			break;
			default:
			break;
			}



		if(actualiza==2)									//Hay cambio en alguna salida.
			{
			salidanalog(aout);							//Auntaliza salida analógica.

			if(valbit(cond, 0)==1 )						//R1_R0_T1_T0  Transistor 0
				{
				SetDCPWM1(0x3FF-pwm0);					//Actualiza PWM1
				}
			else
				OUD0=valbit(dous, 0);					//R1_R0_T1_T0__Actualiza Digital0

			if(valbit(cond, 1)==1)						//R1_R0_T1_T0  Transistor 1
				{
				SetDCPWM2(0x3FF-pwm1);					//Actualiza PWM2
				}
			else
				OUD1=valbit(dous, 1);					//R1_R0_T1_T0__Actualiza Digital1

			OUR0=valbit(dous, 2);						//R1_R0_T1_T0__Actualiza Relay0
			OUR1=valbit(dous, 3);						//R1_R0_T1_T0__Actualiza Relay1
			actualiza=0;									   //Valores ya actualizados.
			}

	rueda*=2;												//Mueve señalización.
		if(rueda==0)
      	rueda=1;
		actualed(rueda);
	  	}
   //rueda*=actualiza;
	else													//Hay alarma.
   {
	if(actualiza==2 || actualiza==3)				//Hay cambio en alguna salida.
			{
			salidanalog(aout);							//Auntaliza salida analógica.
			if(valbit(cond, 0)==1 )						//R1_R0_T1_T0  Transistor 0
				{
				SetDCPWM1(0x3FF-pwm0);					//Actualiza PWM1
				}
			else
				OUD0=valbit(dous, 0);					//R1_R0_T1_T0__Actualiza Digital0
			if(valbit(cond, 1)==1)						//R1_R0_T1_T0  Transistor 1
				{
				SetDCPWM2(0x3FF-pwm1);					//Actualiza PWM2
				}
			else
				OUD1=valbit(dous, 1);					//R1_R0_T1_T0__Actualiza Digital1

			OUR0=valbit(dous, 2);						//R1_R0_T1_T0__Actualiza Relay0
			OUR1=valbit(dous, 3);						//R1_R0_T1_T0__Actualiza Relay1
			}
		actualiza=0;									   //Valores ya actualizados.
		}
}



//_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/
//CONFIGURA: Configura PIC
//_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/
void configura(void)
{
TRISD = 0b00000000;							//Configura puerto D.
TRISB = 0b11000100;							//Configura puerto B.

PORTDbits.RD3=1;
PORTBbits.RB4=1;
PORTDbits.RD0=1;
PORTDbits.RD1=1;



TRISA = 0b00001111;							//Configura puerto A.
TRISC = 0b10110000;							//Configura puerto C.
TRISE = 0b00000000;							//Configura puerto E.


PORTCbits.RC2=0;	//Salida digital0.
PORTCbits.RC1=0;	//Salida digital1.
PORTBbits.RB0=0;	//Salida relé0.
PORTBbits.RB1=0;	//Salida relé1.


													//ADC
OpenADC(ADC_FOSC_4 & ADC_RIGHT_JUST & ADC_0_TAD, ADC_CH0 & ADC_INT_OFF & ADC_REF_VDD_VSS, ADC_4ANA);//Abre ADC- Analog canal 0 a 9, no existen 5_6_7

//PWM
OpenTimer2(T2_PS_1_1);						//Config. timer2, para las PWM.
//Salidas PWM1_PWM2.

//OpenPWM1(0xFF);  								//PWM1 a frecuencia máxima.
//SetDCPWM1(0x3FF); 									//Inicialmente salida PWM0 = 0.
//OpenPWM2(0xFF);  								//PWM2 a frecuencia máxima.
//SetDCPWM2(0x3FF); 									//Inicialmente salida PWM1 = 0.

													//USART
//OpenUSART(USART_TX_INT_OFF & USART_RX_INT_ON & USART_ASYNCH_MODE & USART_EIGHT_BIT & USART_CONT_RX & USART_BRGH_HIGH, 103);//Conf. USART
////OpenUSART(USART_TX_INT_OFF & USART_RX_INT_ON & USART_ASYNCH_MODE & USART_EIGHT_BIT & USART_CONT_RX & USART_BRGH_HIGH, 34);//Conf. USART 57600
OpenUSART(USART_TX_INT_OFF & USART_RX_INT_ON & USART_ASYNCH_MODE & USART_EIGHT_BIT & USART_CONT_RX & USART_BRGH_HIGH, 16);//Conf. USART 115200
//OpenUSART(USART_TX_INT_OFF & USART_RX_INT_ON & USART_ASYNCH_MODE & USART_EIGHT_BIT & USART_CONT_RX & USART_BRGH_HIGH, 8);//Conf. USART

													//INTERRUPCIONES
RCONbits.IPEN = 0;	  						//Config. int. sin prioridades.
INTCON = 0b11000000;							//Habilitamos PEIE y GIE (1)
INTCON3 = 0b00000000;						//Deshabilitamos todas las
PIE1 = 0b00100000;							//interrupciones menos la RX
PIE2 = 0b00000000;							//originada por la USART
//IPR1bits.RCIP=0;							//Prioridad de RX USART baja.
UCFGbits.UTRDIS=1;							//Idem. On-chip transceiver disabled.
UCONbits.USBEN=0;								//Para utilizar RC4 y RC5 como Inputs -> USB disable.

VIDA=0;											//Apaga LED de vida.
RX_TXp=0;										//Habilitada escucha RX (485)

ACLR=1;											//
Delay10KTCYx(200);							//
ACLR=0;											//
Delay10KTCYx(200);							//
//CNF2=1;											//Salida analógica 0-5V, activa paso por la resistencia.
CNF2=0;											//Salida analógica 0-20mA/420mA, desactiva paso por resistencia.


actuanalog(0x6A,0x8000);					//Resetea el equipo.
Delay1KTCYx(200);								//Pone a cero la salida analógica.
actuanalog(0xAA,0xA00C);					//Por defecto 4-20mA.
//actuanalog(0xAA,0xE00C);					//Por defecto 0-24mA.
//actuanalog(0xAA,0x600C);					//Por defecto 0-20mA.


Delay1KTCYx(200);								//Pone a cero la salida analógica.
//actuanalog(0x80,0x0FFF);					//Salida valor máximo.
actuanalog(0x80,0x0000);					//Salida valor mínimo.

Delay1KTCYx(200);								//Temporizador.
ADCON1 = 0B00001101; 	//<(* ??? *)>\\			//CH0, CH1, CH2 y CH3.
}




//_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/
//AUTORESETUART: Autodesbloque de la UART
//_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/_/
void autoresetuart(void)
{
char temp;

if(RCSTAbits.OERR ==1 || RCSTAbits.FERR==1)
	{
	temp=RCREG;
	temp=RCREG;
	temp=RCREG;

	RCSTAbits.CREN=0;
	Nop();
	RCSTAbits.CREN=1;

	temp=RCREG;
	TXSTAbits.TXEN=0;
	Nop();
	TXSTAbits.TXEN=1;
	//RCSTAbits.OERR=0; //Formalismo
	}
}



//----------------------------------------------------------------------------
//      M A I N
//----------------------------------------------------------------------------
void main(void)
{
  unsigned char refrescar;

  configura();							//Configura periféricos.
  inicialmem();							//Toma valores de comienzo de EEPROM.

  //-- Bucle principal
  while(1) {

    //-- Gestionar entradas, salidas, PID y alarmas
    //-- Solo se hace al comenzar un ciclo nuevo,
    //-- determinado por la variable tvida
    refrescar = vida();

    //-- si toca refrescar
    if (refrescar==1)
      gestainout();

    //-- Auto-reseteo de la UART, por si hubiese un error
	  autoresetuart();
    
    //-- Refresco del Watch-dog. Estamos vivos
    ClrWdt();
  }
}
