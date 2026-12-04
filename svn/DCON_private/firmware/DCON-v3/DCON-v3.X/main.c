
//*************************************************************************
//*  FIRMWARE TARJETA DCON
//*  Version: 3.0 (a.k.a  Rayo McQueen)
//*  Fecha: 26-Abril-2013
//*------------------------------------------------------------------------
//* DEUTECNO, S.L
//*  Programadores:  David Yañez, Juan Gonzalez (Obijuan)
//*************************************************************************

#include <p18f4550.h>
#include <plib/timers.h>
#include <plib/pwm.h>
#include <plib/adc.h>
#include <delays.h>
#include <plib/usart.h>
#include <stdlib.h>
#include <math.h>

//-- Configuracion del pic: Watchdog, divisores, reset, etc
#include "dcon_pic_conf.h"

//-- Informacion y definiciones de las tramas de comunicacion
#include "dcon_frames.h"

//-- Registros de la dcon. Documentacion, funciones y definiciones
#include "dcon_regs.h"

//-- Asignacion de pines en la tarjeta DCON
#include "dcon_pins.h"

//-- Funciones y constantes para el conversor D/A  AD5410
#include "chip_ad5410.h"

//-- Funciones de conversion de datos y lectura de bits (valcar, valbit...)
#include "conversions.h"

//-- Funciones de acceso a los leds y generacion secuencias
#include "leds.h"

//------------------------------------------------------
//--   VARIABLES GLOBALES
//------------------------------------------------------

//-- Variables de almacenamiento de los registros -----------------------
unsigned char direc;      //-- Direccion DCON
unsigned char dous;			  //-- Salidas digitales
unsigned int  aout;       //-- Salida analogica
unsigned char cond;       //-- Configuracion entradas digitales
unsigned int  cona;       //-- Configuracion entradas analogica

//-- E/S
unsigned int pwm0;						//Valor del PWM0;
unsigned int pwm1;						//Valor del PWM1;
unsigned int ain0;						//Valor entrada analógia 0
unsigned int ain1;						//Valor entrada analógia 1
unsigned int dins;

//-- PID
unsigned char cpid;     //-- Configuracion del PID
unsigned char p;				//-- Parametro P lazo.
unsigned char i;				//-- Parametro I lazo.
unsigned char d;				//-- Parametro D lazo.
unsigned int splc;		  //-- SetPoint lazo.

//-- Alarmas
unsigned int uaa0;			//-- Umbral alarma analog0
unsigned int uaa1;			//-- Umbral alarma analog1
unsigned int cial;			//-- Configuración alarma entradas.
unsigned int coal;			//-- Configuración alarma salidas.
unsigned char almo;	  	//-- Alarma

//-- Otros
unsigned char tvida;				//Periodo muestreo.

//---------------------------------------------------------------------
//-- Variables para control de cambios en registros
//---------------------------------------------------------------------
unsigned int  cona_old;
unsigned char cond_old;
unsigned int  aout_old;
unsigned char dous_old;
unsigned int  splc_old;

//-------------- VARIABLES GLOBALES -----------------------
unsigned int tic = 0;  //-- Temporizacion para los leds

//----- Variables de RUTINA DE ATENCION INT.
unsigned char estado_rx = RX_ESPERANDO_CABECERA;
unsigned char dir = 0;      //-- Direccion de la trama recibida
unsigned char modo = 0;     //-- Tipo de trama: lectura/escritura
unsigned int  reg_dir = 0;  //-- Direccion del registro
unsigned int  dato = 0;     //-- Campo valor de la trama recibida
unsigned char trama_ok = 0; //-- Trama recibida

//--- PID
int e0 = 0;				//-- Error 0 para lazo PID
int e1 = 0;				//-- Error 1 para lazo PID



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

//------------------------------------------------------
//-- Transmitir un caracter en 2 digitos ascii hexa
//------------------------------------------------------
void serial_write_char(unsigned char val)
{
  serial_write(bin2hex1(val >> 4));
  serial_write(bin2hex1(val & 0xF));
}

//------------------------------------------------------
//-- Transmitir un entero en 4 digitos ascii hexa
//------------------------------------------------------
void serial_write_int(unsigned int val)
{
  serial_write(bin2hex1(val >> 4*3));
  serial_write(bin2hex1( (val >> 4*2) & 0xF));
  serial_write(bin2hex1( (val >> 4*1) & 0xF));
  serial_write(bin2hex1(val & 0xF));
}

//***************************************************************************
//-----  FUNCIONES DE ACCESO A LOS RECURSOS DE LA DCON / PIC
//***************************************************************************
//----------------------------------------------------------------
//-- Lectura de las entradas digitales
//-- Devuelve los dos bits de las entradas digitales en los dos
//-- bits de menor peso
//----------------------------------------------------------------
inline unsigned char digital_read(void)
{
  return (IND1 << 1) | IND0;
}

//-----------------------------------------
//--  Lectura del conversora A/D
//-----------------------------------------
unsigned int A2D(char canal)
{
  ADCON1 = 0B00001101; 	//<(* ??? *)>

  //-- Seleccionar el cana A/D
  switch(canal) {
    case 0:                //-- Termopar 0. Canal 0
      SetChanADC(ADC_CH0);
      break;

    case 1:
      SetChanADC(ADC_CH1);
      break;

    case 2:
      SetChanADC(ADC_CH2);
      break;

    case 3:
      SetChanADC(ADC_CH3);
      break;
  }

  //-- Activar la conversion y esperar a que finalice
  ConvertADC();
  while(BusyADC()){}

  //-- Devolver la muestra
  return ReadADC();						//Lee y envía valor señal analógica.
}

//*******************************************************************
//**    FUNCIONES DE ACCESO A LOS REGISTROS DCON (En RAM)
//*******************************************************************

//--------------------------------------------------------------------
//-- Lectura de registros
//-- Hace el mapeo entre direccion y variable donde esta almacenado
//-- el registro
//-- Entrada:  Direccion del registro DCON
//-- Devuelve: El valor del registro
//---------------------------------------------------------------------
unsigned int dreg_read(unsigned char dir)
{

  switch(dir)	{

    case DIRC_ADDR:
      return direc;

		case DINS_ADDR:
      return dins;

		case AIN0_ADDR:
      return ain0;
			
		case AIN1_ADDR:
      return ain1;

		case DOUS_ADDR:
      return dous;

    case AOUT_ADDR:
      return aout;

		case PWM0_ADDR:
      return pwm0;

		case PWM1_ADDR:
      return pwm1;

		case COND_ADDR:
      return cond;
			
		case CONA_ADDR:
      return cona;

		case CPID_ADDR:
      return cpid;

    case PPID_ADDR:
      return p;

		case IPID_ADDR:
      return i;

    case DPID_ADDR:
      return d;

		case SPLC_ADDR:
      return splc;

		case UAA0_ADDR:
      return uaa0;

    case UAA1_ADDR:
      return uaa1;

		case CIAL_ADDR:
      return cial;

		case COAL_ADDR:
      return coal;

    case VIDA_ADDR:
      return tvida;

		case ALMO_ADDR:
      return almo;
  }

  //-- Invalid register
  return 0;
}

//--------------------------------------------------------------------
//-- Escritura en registros
//-- Hace el mapeo entre direccion y variable donde esta almacenado
//-- el registro
//-- Entradas:
//--    Dir: Direccion del registro DCON
//--    dato: valor a guardar en el registro
//--
//-- El dato se guarda tanto en la variable corresponidente (RAM) como
//-- en la memoria EEPROM
//---------------------------------------------------------------------
void dreg_write(unsigned char dir, unsigned int dato)
{
  
	switch(dir)													
		{
		case DIRC_ADDR:	
			direc=dato;
      dreg_eeprom_write(DIRC_ADDR, direc);
			break;

		case DOUS_ADDR:
      dous_old=dous;
			dous=dato;
			break;

		case AOUT_ADDR:
      aout_old = aout; //-- Almacenar valor anterior
			aout = dato;     //-- Almacenar nuevo valor
			break;

		case PWM0_ADDR:
			pwm0=dato;
			break;

		case PWM1_ADDR:
			pwm1=dato;
			break;

		case COND_ADDR:
      cond_old = cond;
			cond=dato;
      dreg_eeprom_write(COND_ADDR, dato);
			break;

		case CONA_ADDR:
      cona_old = cona;
			cona=dato;
      dreg_eeprom_write(CONA_ADDR, dato);
			break;

		case CPID_ADDR:											//Configura PID.
			cpid=dato;
      dreg_eeprom_write(CPID_ADDR, dato);
			break;

		case PPID_ADDR:											//Valor variable P.
			p=dato;
      dreg_eeprom_write(PPID_ADDR, dato);
			break;

		case IPID_ADDR:											//Valor variable I.
			i=dato;
      dreg_eeprom_write(IPID_ADDR, dato);
			break;

		case DPID_ADDR:											//Valor variable D.
			d=dato;
      dreg_eeprom_write(DPID_ADDR, dato);
			break;

		case SPLC_ADDR:
      splc_old = splc;
			splc=dato;
			break;

		case UAA0_ADDR:											//Umbral alarma analógica 0.
			uaa0=dato;
      dreg_eeprom_write(UAA0_ADDR, uaa0);
			break;

		case UAA1_ADDR:											//Umbral alarma analógica 1.
			uaa1=dato;
      dreg_eeprom_write(UAA1_ADDR, uaa1);
			break;

		case CIAL_ADDR:											//Configuración Alarmas Entrada.
			cial=dato;
      dreg_eeprom_write(CIAL_ADDR, cial);
			break;

		case COAL_ADDR:											//Confituración Alarmas Salida.
			coal=dato;
      dreg_eeprom_write(COAL_ADDR, coal);
			break;

		case VIDA_ADDR:
			tvida=dato;
      dreg_eeprom_write(VIDA_ADDR, tvida);
			break;

		case ALMO_ADDR:											//Alarma Modo RUN/STOP.
			almo=dato;
			break;

		default:
			break;
		}
}

/*----------------------------------------------------------------------------
 * Temporizacion. Devuelve 1 cuando ha transcurrido un ciclo. Al comienzo
 * del ciclo es cuando se gestionan las entradas/salidas y PID
 *---------------------------------------------------------------------------*/
char vida(void)
{
  static int contar = 0;

  //-- Ha finalizado un ciclo
  if(contar==(int)tvida*60) {
    contar=0;
    return 1;
  }

  //-- Estamos en el ciclo actual
  contar++;
  return 0;
}


/*****************************************************************************
 *   Inicializar los registros de memoria
 *  Si nunca antes se ha configurado el equipo se asignan los valores por
 *  defecto y se graban en la eeprom
 *
 *   Si la placa ya está configurada, se leen los valores de la eeprom
 *
 *****************************************************************************/
int inicializar_registros(void)
{
  //-- Obtener la direccion de la DCON (de la eeprom)
  direc = dreg_eeprom_read(DIRC_ADDR);

  //-- Inicializar las salidas a 0 (valores por defecto)
  dous = 0;		// Salidas digitales.
	aout = 0;		// Salida analógica.
	pwm0 = 0;		// PWM0.
	pwm1 = 0;		// PWM1.

  //-- Set-point
  splc   = 0;

  //-- Cuando se programa el pic con un firmware nuevo, la eeprom se
  //-- inicializa a 0xFF.  En ese caso, direc es 0xFF
  //-- La primera vez que arranca la Dcon se graban en la eeprom los
  //-- valores por defecto de los registros.
  if(direc==0xFF) {

    //-- Inicializar los registros dcon con los valores por defecto
	  direc= DIRC_INI;
    cond = COND_INI;
    cona = CONA_INI;
    cpid = CPID_INI;
    p = PPID_INI;
    i = IPID_INI;
    d = DPID_INI;
    uaa0 = UAA0_INI;
    uaa1 = UAA1_INI;
    cial = CIAL_INI;
	  coal = COAL_INI;
    tvida = VIDA_INI;
    almo = ALMO_INI;

    //-- Almacenar los registros DCON en la eeprom
    dreg_eeprom_write(DIRC_ADDR, direc);
    dreg_eeprom_write(COND_ADDR, cond);
    dreg_eeprom_write(CONA_ADDR, cona);
    dreg_eeprom_write(CPID_ADDR, cpid);
    dreg_eeprom_write(PPID_ADDR, p);
    dreg_eeprom_write(IPID_ADDR, i);
    dreg_eeprom_write(DPID_ADDR, d);
    dreg_eeprom_write(UAA0_ADDR, uaa0);
    dreg_eeprom_write(UAA1_ADDR, uaa1);
    dreg_eeprom_write(CIAL_ADDR, cial);
    dreg_eeprom_write(COAL_ADDR, coal);
    dreg_eeprom_write(VIDA_ADDR, tvida);
    dreg_eeprom_write(ALMO_ADDR, almo);
	}

  //-- Arranque normal: Inicializar los registro DCON
  //-- con sus valores por defecto almacenados en eeprom
  else {
    cond =  dreg_eeprom_read(COND_ADDR);
    cona =  dreg_eeprom_read(CONA_ADDR);
    cpid =  dreg_eeprom_read(CPID_ADDR);
    p =     dreg_eeprom_read(PPID_ADDR);
    i =     dreg_eeprom_read(IPID_ADDR);
    d =     dreg_eeprom_read(DPID_ADDR);
    uaa0 =  dreg_eeprom_read(UAA0_ADDR);
    uaa1 =  dreg_eeprom_read(UAA1_ADDR);
    cial =  dreg_eeprom_read(CIAL_ADDR);
    coal =  dreg_eeprom_read(COAL_ADDR);
    tvida = dreg_eeprom_read(VIDA_ADDR);
    almo =  dreg_eeprom_read(ALMO_ADDR);
	}

  //-- Inicializar variables de cambio en registro
  cona_old = cona;
  cond_old = cond;
  dous_old = dous;
  aout_old = aout;
  splc_old = splc;

}


//-----------------------------------------------------------------
//-- Lectura de las entradas analogicas
//-- ENTRADAS:
//--   canal:  Entrada analogica a leer
//--     0 --> para AIN0
//--     1 --> para AIN1
//-----------------------------------------------------------------
unsigned int entradanalog(char canal)
{
  unsigned int ajuste420;
  char ad_ch_termo;
  char ad_ch_analog;
  char conf;
  
  //-- Asignar el canal ad segun la entrada analogica indicada
  switch(canal){
    case 0: 
      ad_ch_termo =  0;
      ad_ch_analog = 1;
      break;

    case 1:
      ad_ch_termo =  2;
      ad_ch_analog = 3;
      break;
  }

  //-- Leer configuracion
  conf = valcar(cona, canal);

  //-- Entrada de tipo 0-20ma, 0-5V
  if (conf == CONF_0_20mA || conf == CONF_0_5V)
    return A2D(ad_ch_analog);
  
  //-- Entrada de termopar
  if (conf == CONF_TERMOPAR)
    return A2D(ad_ch_termo);
  
  //-- Entrada 4 - 20ma
  if (conf == CONF_4_20mA) {
    
    ajuste420 = A2D(ad_ch_analog);
    
		if(ajuste420 < 205)
				ajuste420=0;
			else
				ajuste420=(unsigned int) (1.251*(float)(ajuste420-205));
    
		return ajuste420;
  }

  //-- Aqui no deberia llegar
  return 0;
}

//*********************************************************************
//-- NUEVA RUTINA DE ATENCION A LAS INTERRUPCIONES
//---------------------------------------------------------------------
//-- Se realiza el analisis de la trama segun van llegando los caracteres
//--
//-- Se emplea un automata. En cada estado se analiza un campo de la
//--  trama
//**********************************************************************

void interrupt nueva_isr(void)
{
  unsigned char car;
  unsigned char bin;

  //-- Contador para el campo valor
  static unsigned char cont;

  //---- Interrupcion de caracter recibido por la UART ------------
  if(PIR1bits.RCIF) {
    car=RCREG;		// Leer dato recibido
    PIR1bits.RCIF=0;    // Quitar flag de interrupcion

    //-- Solo se admiten digitos ascii hexadecimales: '0'..'9','A'..'F'
    //-- Si lo recibido no es eso, se descarta la trama
    //-- (salvo en el estado inicial que se permite el caracter de inicio
    //--  de trama (FRAME_HEADER)
    //--  Si el caracter invalido es el de comienzo de trama,
    //--  se va al estado RX_DIR1, para leer tramas con solapamiento
    if (estado_rx != RX_ESPERANDO_CABECERA) {

      //-- Convertir de binario
      bin = hex2bin(car);
      //-- Si es invalido volver al estado inicial. Trama descartada
      if (bin == INVALID) {
          if (car == ':')
            estado_rx = RX_DIR1;  //-- Solapamiento
          else
            estado_rx = RX_ESPERANDO_CABECERA; //-- Vuelta al estado ini.

        return;
      }
    }

    //-- Procesar el caracter recibido (que sabemos que es valido
    switch (estado_rx) {

      case RX_ESPERANDO_CABECERA:
        if (car == FRAME_HEADER) {
          estado_rx = RX_DIR1;
        }
        break;

      case RX_DIR1:
        estado_rx = RX_DIR2;

        //-- Leer byte mas significativo de la direccion
        dir = bin << 4;
        break;

      case RX_DIR2:
        //-- Leer byte menos significativo
        //-- La direccion esta completa
        dir += bin;

        //-- Si la trama es para esta dcon se pasa al estado
        //-- siguiente. De lo contrario descartamos la trama volviendo
        //-- al estado inicial
        if (dir == direc || dir == 0)
          estado_rx = RX_FUNC;
        else
          estado_rx = RX_ESPERANDO_CABECERA;

        break;

      case RX_FUNC:
          if (car == FRAME_READ || car == FRAME_WRITE) {
              estado_rx = RX_REG1;
              modo = car;
          }
          else
              estado_rx = RX_ESPERANDO_CABECERA;
          break;

      case RX_REG1:
        estado_rx = RX_REG2;

        //-- Leer byte mas significativo de la direccion del reg
        reg_dir = bin << 4;
        break;

      case RX_REG2:
        //-- Leer byte menos significativo
        //-- La direccion del registro esta completa
        reg_dir += bin;

        //-- Si la direccion del registro es incorrecta, se descarta
        //-- la trama
        if (reg_dir < MAX_DIR) {
          estado_rx = RX_VALOR;
          dato = 0;  //-- Inicializar dato
          cont = 3;  //-- Contador de digitos a recibir
        }
        else
          estado_rx = RX_ESPERANDO_CABECERA;
        break;

       //-- En este estado se leen los 4 digitos del campo valor
       case RX_VALOR:
         dato |= (bin << cont*4);

         if (cont == 0) {
           //-- Trama correcta recibida. Lista para su procesamiento
           trama_ok = 1;
           estado_rx = RX_ESPERANDO_CABECERA;
         }
         else
           cont--;
         break;
    }
  }
}


//---------------------------------------------------------------------------
//-- Actualizar la salida analogica
//-- La salida final se escala segun el campo CONA_LIMIT del registro cona
//-- ENTRADA:
//--    Valor de 10 bits que se saca por AOUT
//---------------------------------------------------------------------------
void salidanalog(unsigned int salida)
{
  unsigned char cont;
  unsigned int convert=0;
  unsigned char limit;

  //-- El conversor A/D es de 12 bits. Hay que convertir la salida de 10 a 12
  //-- bits
  salida = salida << 2;

  //-- Leer la limitacion de potencia
  limit = valcar(cona, CONA_POWER);

  //-- Establecer la limitacion de potencia
  //-- Limit == 0 significa no limitacion
  if (limit != 0) {
    
    //-- La potencia esta limitada
    salida = (salida * limit) / 10;
  }
  
  //-- Enviar al conversor A/D el nuevo valor
  //-- En el registros de datos del conversor, el valor de 12 bits debe
  //-- estar alineado hacia la izquierda.
  salida = salida << 4;
  ad5410_write(AD5410_DATA, salida);

}


//---------------------------------------------------
//-- Controlador PID
//-- Calculado directamente segun la formula del pid
//----------------------------------------------------
unsigned int PID(unsigned int u)
{
  static double pout = 0;

  //TODO: Limitar el controlador a una franaja de error de 300 grados aprox.
  //-- Para errores mayores:  salida= 1023
  //-- Idem en negativa

  //-- Obtener el error
  e0 = splc - u;

  //-- El control solo se hace cuando el valor absoluto del error es
  //-- menor de 100 grados. Asi evitamos errores de overflow
  if (e0 > 100) return 1023;  //-- Devolver valor maximo
  if (e0 < -100) return 0;    //-- Devolver valor minimo

  //-- Calcular salida: proporcional al error
  pout = p * e0 +        //-- Proporional al error
         i * e1 * 0.01;  //-- Proporcional al error acumulado (escalado 0.01)

  //-- Error acumulado
  e1 = e1 + e0;

  //-- Saturacion superior. La salida analogica es de 10 bits
  if (pout > 1023.0)
    return 1023;

  //-- Saturacion inferior: No hay salida negativa
  else if (pout < 0)
    return 0;
  
  else
    return (int) round(pout);
}

//----------------------------------------------------------
//-- Configurar las salidas digitales segun como indiquen
//-- los bits del registro COND
//----------------------------------------------------------
void set_digital_conf()
{
  if( valbit(cond, COND_DO0) == COND_PWM )			//-- Salida DO0:  PWM
	  OpenPWM1(0xFF);  							              //-- Maxima frecuencia
	else
		ClosePWM1();								                //-- Cerrar PWM1 (Formalismo)

	if(valbit(cond, COND_DO1) == COND_PWM)				//-- Salida  DO1: PWM
	  OpenPWM2(0xFF);							                //-- Maxima frecuencia
	else
		ClosePWM2();
}

//-----------------------------------------------------------
//-- Configurar las salidas analogicas segun los valores
//-- de los digitos hexa del registro CONA
//-----------------------------------------------------------
void set_analog_conf()
{
  //-- Configurar Entrada analogica 0
  switch (valcar(cona, CONA_AIN0)) {

    case CONF_TERMOPAR:
      CNF3 = 0;			//-- Desactivar rele
      break;

    case CONF_0_20mA:
      CNF3=1;				//-- Activar rele
		  CNF0=1;				//-- Poner resistencia de 250Ohm
      break;

    case CONF_4_20mA:
      CNF3=1;				//-- Activar rele
		  CNF0=1;				//-- Poner resistencia de 250Ohm
      break;

    case CONF_0_5V:
      CNF3=1;				//-- Activar rele
		  CNF0=0;				//-- Quitar resistencia 250Ohm
      break;
  }

  //-- Configurar Entrada analogica 1
  switch (valcar(cona, CONA_AIN1)) {

    case CONF_TERMOPAR:
      CNF4 = 0;			//-- Desactivar rele
      break;

    case CONF_0_20mA:
      CNF4=1;				//-- Activar rele
		  CNF1=1;				//-- Poner resistencia de 250Ohm
      break;

    case CONF_4_20mA:
      CNF4=1;				//-- Activar rele
		  CNF1=1;				//-- Poner resistencia de 250Ohm
      break;

    case CONF_0_5V:
      CNF4=1;				//-- Activar rele
		  CNF1=0;				//-- Quitar resistencia 250Ohm
      break;
  }

  //-- Configuracion salida analogica
  switch(valcar(cona, CONA_AO)) {
    
    case CONF_0_20mA:
      CNF2 = 0;					          //-- Desactivar paso por resistencia
      
      //-- Conf. conversor para salida 0-24ma
      ad5410_write(AD5410_CTRL, AD5410_CONF_0_24);
      break;

    case CONF_4_20mA:
      CNF2=0;										//-- Desactivar paso por resistencia

      //-- Conf. AD para salida 4-20ma
      ad5410_write(AD5410_CTRL, AD5410_CONF_4_20);
      break;
   
    case CONF_0_5V:
      CNF2=1;										//-- Activar paso por la resistencia.

      // Conf. conversor para salida 0-20ma
      ad5410_write(AD5410_CTRL, AD5410_CONF_0_20);
      break;
  }

}

//---------------------------------------------------------
//-- Establecer la configuracion inicial de PID
//---------------------------------------------------------
void set_pid_conf()
{
  //-- Inicializar todos los errores
	e0 = 0;
	e1 = 0;
}

//----------------------------------------------------
//-- Establecer los valores de las salidas digitales
//----------------------------------------------------
void digital_write()
{
  //-- Salidas PWM
	if(valbit(cond, COND_DO0) == COND_PWM )
	  SetDCPWM1(0x3FF-pwm0);		           //-- Actualizar PWM1
	else
		OUD0 = valbit(dous, DOUS_T0);			  //-- Actualizar salida digital normal

	if(valbit(cond, COND_DO1) == COND_PWM)
	  SetDCPWM2(0x3FF-pwm1);					    //-- Actualizar PWM2
	else
		OUD1 = valbit(dous, DOUS_T1);		    //-- Actualizar salida digital normal

  //-- Salidas por Rele
	OUR0 = valbit(dous, DOUS_R0);
	OUR1 = valbit(dous, DOUS_R1);
}

//--------------------------------------------------------------
//--  Establecer los valores de la salida analogica
//--------------------------------------------------------------
void analog_write()
{
  //-- Salida analogica
  salidanalog(aout);
}

//------------------------------------------------------------------
//--  Realizar la accion que corresponda cuando se ha disparado la
//--  alarma disp
//--  ENTRADAS:
//--    disp:  Alarma que se ha disparado:
//--           COAL_DI0, COAL_DI1, COAL_AIN0, COAL_AIN1
//--------------------------------------------------------------------
void alarma_accion(unsigned char disp)
{

  //-- En todos los casos la salida analogica se pone a 0
  dreg_write(AOUT_ADDR, 0);

  //-- Algunas salidas digitales se activan segun la configuracion:
  switch(valcar(coal, disp)) {

    case COAL_ALL_OFF:
      dreg_write(DOUS_ADDR, 0);   //-- Todas las salidas digitales a 0
      break;

    case COAL_DO0_ON:
      dreg_write(DOUS_ADDR, 1);  //-- Activar DO0, resto a 0
      break;

    case COAL_DO1_ON:
      dreg_write(DOUS_ADDR, 2);  //-- Activar DO1, resto a 0
      break;

    case COAL_R0_ON:
      dreg_write(DOUS_ADDR, 4);  //-- Activar R0, resto a 0
      break;

    case COAL_R1_ON:
      dreg_write(DOUS_ADDR, 8);  //-- Activar R1, resto a 0
      break;

  }

  //-- Estamos en estado de alarma. Forzar las salidas
  //-- (No esperamos a hacerlo en el bucle principal)
  analog_write();
  digital_write();

  dous_old = dous;
  aout_old = aout;

}

//-------------------------------------------------------------
//--  Comprobar el estado de las entradas y disparar la alarma
//--  correspondiente, segun la configuracion
//--------------------------------------------------------------
void procesar_alarmas()
{

  unsigned int conf;
  unsigned char vbit;

  //-- Solo se procesan las alarmas en el modo RUN
  //-- Si estamos en modo STOP no se hace nada
  if (valcar(almo, ALMO_MODO) == STOP) {
	  almo==0; 		//-- Ponemos las alarmas a cero.
    return;
  }


  //---------------- Comprobar alarma de DI0 -----------------------
  conf = valcar(cial, CIAL_DI0);  //-- Leer configuracion
  vbit = valbit(dins, DINS_DI0);  //-- Leer DI0

  //-- Alarma disparada por haber bien 1 en DI0 (con confi. log. positiva)
  //--  o bien 0 en DI0 cuando la configuracion es en logica negativa
  if (conf == CIAL_POS && vbit == 1 ||
      conf == CIAL_NEG && vbit == 0 ) {

    almo = 0x11;
    alarma_accion(COAL_DI0);

    return;
  }

 //------------------ Comprobar alarma de DI1 -----------------------------
  conf = valcar(cial, CIAL_DI1);  //-- Leer configuracion
  vbit = valbit(dins, DINS_DI1);  //-- Leer DI1

  //-- Alarma disparada por haber bien 1 en DI1 (con confi. log. positiva)
  //--  o bien 0 en DI0 cuando la configuracion es en logica negativa
  if (conf == CIAL_POS && vbit == 1 ||
      conf == CIAL_NEG && vbit == 0 ) {

    almo = 0x21;
    alarma_accion(COAL_DI1);

    return;
  }

	//----------------- Comprobar alarma de AIN0 ---------------------------
  conf = valcar(cial, CIAL_AIN0);  //-- Leer configuracion

  if (conf == CIAL_POS && ain0 >= uaa0 ||
      conf == CIAL_NEG && ain0 <= uaa0 ) {

     almo = 0x31;
     alarma_accion(COAL_AIN0);

     return;
  }

  //----------------- Comprobar alarma de AIN1 ----------------------------
  conf = valcar(cial, CIAL_AIN1);  //-- Leer configuracion

  if (conf == CIAL_POS && ain1 >= uaa1 ||
      conf == CIAL_NEG && ain1 <= uaa1 ) {

     almo = 0x41;
     alarma_accion(COAL_AIN1);

     return;
  }

}

void procesar_pid()
{
  unsigned int pid_in;  //-- Entradas del pid
  unsigned int pid_out; //-- Salida del pid

  //-- Seleccionar la entrada del PID
  //-- Depende de la configuracion
  switch(cpid) {
    case 1:
    case 3:
    case 5:
      pid_in = ain0;  //-- Configuraciones 1,3,5: entrada AIN0
      break;

    case 2:
    case 4:
    case 6:
      pid_in = ain1;  //-- Configuraciones 2,4,6: entrada AIN1
      break;
  }

  //-- Llamar al controlador PID
  pid_out = PID(pid_in);

  //-- Enviar la salida del pid a la salida configurada
  switch(cpid) {
    case 1:
    case 2:  //-- Configuraciones 1,2: Salida por AOUT
      dreg_write(AOUT_ADDR, pid_out);
      break;

    case 3:
    case 4:  //-- Configuraciones 3,4: Salida por pwm0
      //-- TODO: gestion de cambios en pwm0
      pwm0 = pid_out;
      break;

    case 5:
    case 6:  //-- Configuraciones 5,6: nSalida por pwm1
      //-- TODO: gestion de cambios en pw1
      pwm1 = pid_out;
      break;
  }

}

void procesar_trama()
{
  //-- Si es trama de lectura, devolver el registro correspondiente
  if (modo == FRAME_READ)
    dato = dreg_read(reg_dir);
  else
    //-- Trama de escritura. Guardarlo en los registros de memoria
    dreg_write(reg_dir, dato);

  //-- Enviar trama de respuesta
  //-- Los datos de la trama se encuentran en las variables globales
  //-- dir: direccion dcon (binario)
  //-- modo: Tipo de trama (ascii)
  //-- reg_dir:  Direccion (binario)
  //-- dato: Valor del registro (binario)

   //-- Modo transmision
   RX_TXp = RS485_ENVIAR;
   Delay100TCYx(20);

   //-- Enviar la trama de respuesta
   //-- Todas las tramas son iguales, salvo si se lee el registro VERF
   //-- con la version del firmware
   if (reg_dir == VERF_ADDR) {
     serial_write(':');
     serial_write('D');
     serial_write('E');
     serial_write('U');
     serial_write('-');
     serial_write('v');
     serial_write('3');
     serial_write('.');
     serial_write('0');
     serial_write('0');
   }
   else {
     //-- Trama estandar
     //-- Enviar los 10 caracteres de la trama
     serial_write(FRAME_HEADER);
     serial_write_char(dir);
     serial_write(modo);
     serial_write_char(reg_dir);
     serial_write_int(dato);
     while (BusyUSART());
   }

   //-- Vuelta al modo escucha
   RX_TXp = RS485_ESCUCHAR;

   //-- Limpiar flag de trama
   trama_ok = 0;
}

//---------------------------------------
//-- Configurar los recursos de la dcon
//---------------------------------------
void configurar_dcon(void)
{
  unsigned char uart_config;
  unsigned char adc_config;

  //-- Configurar los puertos
  TRISA = 0b00001111;
  TRISB = 0b11000100;
  TRISC = 0b10110000;
  TRISD = 0;				
  TRISE = 0;

  //-- Configuracion inicial de la DCON
  CNF0 = 1;
  CNF1 = 1;
  CNF2 = 0;
  CNF3 = 1;
  CNF4 = 1;

  //-- Por defecto, todas las salidas a 0
  OUD0 = 0;
  OUD1 = 0;
  OUR0 = 0;
  OUR1 = 0;

  //---- Configurar el conversor A/D ----------
  OpenADC(ADC_FOSC_4 & ADC_RIGHT_JUST & ADC_0_TAD,
          ADC_CH0 & ADC_INT_OFF & ADC_REF_VDD_VSS,
          ADC_4ANA);

  //--- Configurar PWM -----------------
  OpenTimer2(T2_PS_1_1);		//-- Timer2


  //----- Configurar la UART ---------------
  uart_config = USART_TX_INT_OFF  &
                USART_RX_INT_ON   &
                USART_ASYNCH_MODE &
                USART_EIGHT_BIT   &
                USART_CONT_RX     &
                USART_BRGH_HIGH;

  OpenUSART(uart_config, 16);

  //---------- INTERRUPCIONES ---------------------------------
  RCONbits.IPEN = 0;	  //-- Config. int. sin prioridades.
  INTCON = 0b11000000;	//-- Habilitar PEIE y GIE (1)
  INTCON3 = 0b00000000;	//-- Deshabilitar todas las
  PIE1 = 0b00100000;	  //-- interrupciones menos la RX
  PIE2 = 0b00000000;	  //-- originada por la USART
  UCFGbits.UTRDIS=1;	  //-- Idem. On-chip transceiver disabled.
  UCONbits.USBEN=0;	    //-- Para utilizar RC4 y RC5 como Inputs -> USB disable.

  //-- Inicializar el conversor D/A AD5410 
  ad5410_ini();

  //-- Poner los leds en estado inicial
  leds(0x5555);

  //-- Habilitar la escucha a traves del RS485. Listo para recibir
  RX_TXp = RS485_ESCUCHAR;
}


//------------------------------------------------------------------------
//  Desbloquear la UART en caso de que haya ocurrido un error en las
//  comunicaciones
//-------------------------------------------------------------------------
void autoresetuart(void)
{
  char temp;

  if(RCSTAbits.OERR ==1 || RCSTAbits.FERR==1) {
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
  }
}


//-----------------------------------------------------
//-- Establecer la configuracion de las E/S
//-- analogicas, digitales y PID
//--  Solo se establecen si ha habido un cambio en los registros
//-----------------------------------------------------
inline void check_config()
{
  //-- Configuracion entradas analogicas
  if (cona != cona_old) {
    set_analog_conf();
    cona_old = cona;

    //-- Forzar cambio en la salida
    //-- para ello hacemos que aout_old != aout
    aout_old = aout + 1;
  }

  //-- Configuracion entradas digitales
  if (cond != cond_old) {
    set_digital_conf();
    cond_old = cond;
  }

  //-- Configuracion del pid
  if (splc != splc_old) {
    set_pid_conf();
    splc_old = splc;
  }
}

//-----------------------------------------------------------------------
//-- Escribir en las salidas digitales
//-- solo se realiza si ha habido un cambio en los registros de salida
//------------------------------------------------------------------------
inline void outputs_write()
{
  //-- Salida analogica
  if (aout != aout_old) {
    analog_write();
    aout_old = aout;
  }

  //-- Salidas digitales
  if (dous != dous_old) {
    digital_write();
    dous_old = dous;
  }
}

//---------------------------------------------
//-- Devuelve:
//--   1: si no hay alarmas (modo normal)
//--   0: Si se ha disparado alguna
//----------------------------------------------
inline char no_alarms()
{
  return  (valcar(almo,ALMO_ALARM) == NO_ALARM) ? 1 : 0;
}

//----------------------------------------------------------------------------
//      M A I N
//----------------------------------------------------------------------------
void main(void)
{
  unsigned char refrescar;

  //---------------- INICIALIZACION ------------------
  configurar_dcon();
  inicializar_registros();

  //-- Configurar salidas digitales
  set_digital_conf();

  //-- Configurar E/S analogicas
  set_analog_conf();

  //-- Inicializar salidas
  analog_write();
  digital_write();

  //-- Inicializar tic de leds
  tic = 0;

  //---------------- BUCLE PRINCIPAL------------------
  while(1) {

    //-- PARTE ASINCRONA DEL BUCLOE PRINCIPAL---
    //-- Si se ha recibido una trama, procesarla
    if (trama_ok == 1) {
      procesar_trama();
    }

    //-- Auto-reseteo de la UART, por si hubiese un error
	  autoresetuart();

    //-- Refresco del Watch-dog. Estamos vivos
    ClrWdt();

    //-- Gestionar entradas, salidas, PID y alarmas
    //-- Solo se hace al comenzar un ciclo nuevo,
    //-- determinado por la variable tvida
    refrescar = vida();

    //-- Ejecutar la parte SINCRONA del bucle de control -------
    if (refrescar==1) {

      //-- Actualizar temporizacion leds
      tic = (tic + 1) % 16;

      //-- Gestion configuraciones. Si ha habido cambios en los
      //-- registros de configuracion, se reconfigura la dcon
      check_config();

      //-- Leer las entradas
      ain0 = entradanalog(0);
      ain1 = entradanalog(1);
      dins = digital_read();

      //-- Modo normal: No hay alarmas disparadas
      if (no_alarms()) {

        //-- Si pid esta activado...
        if (cpid != 0) {

          //-- Procesar el PID
          procesar_pid();
          
          //-- Secuencia de leds para el modo PID
          secuencia_leds_doble_giro_cruce(tic);
          //secuencia_leds_doble_giro();
        }
        else {
          //-- Pid no activo. Secuencia de leds para el modo NO-PID
          //secuencia_leds_giro_horario(tic);
          secuencia_leds_giro_antihorario(tic);
        }
      
        //-- Comprobar si hay alarmas disparadas
        //-- En ese caso el registro almo tendra el codigo de la 
        //-- alarma disparada. No se volvera a procesar mas alarmas
        //-- hasta que el software no limpie este registro
        procesar_alarmas();
      }

      //-- Estamos en modo alarma
      else {
        //-- Realizar aqui cualquier accion especifica
        
        //-- Secencia de leds para el modo ALARMA
        //secuencia_leds_8(tic);
        secuencia_leds_parpadeo(tic);
      }

      //-- Escribir en las salidas
      outputs_write();

    }
  }
}
