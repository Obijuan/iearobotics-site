/*************************************************************************** */
/* skyled.c                                                                  */
/*---------------------------------------------------------------------------*/
/* Encender/apagar el led del puerto serie mediante comandos serie           */
/*---------------------------------------------------------------------------*/
/* El caracter ASCII '1' enciende el led                                     */
/* El caracter ASCII '0' lo apaga                                            */
/*---------------------------------------------------------------------------*/
/* (c) 2010. Juan Gonzalez (juan@iearobotics.com)                            */
/* (c) 2010. Andres Alvarez Skinner (alvarezskinner@gmail.com)               */
/*---------------------------------------------------------------------------*/
/*  LICENCIA GPL                                                             */
/*****************************************************************************/

//-- Especificar el pic a emplear
#include <pic16f876a.h>

//-- Situacion del led en la Skypic
#define LED RB1

void sci_conf()
{
  //-- Configurar valocidad puerto serie
  //--  Velocidad SPBRG (dec)
  //--   9600      129
  //--   19200     64 
  //--   57600     20
  BRGH=1;
  SPBRG=129;  //-- 9600

  //-- Configuracion puerto serie
  SYNC=0;  //-- Comunicacion asincrona
  SPEN=1;  //-- Habilitar puerto serie (pines)
  CREN=1;  //-- Habilitar receptor
  TXEN=1;  //-- Habilitar transmisor
}

/***********************************************************************/
/* Leer un byte del SCI. Esta funcion se queda esperando hasta que     */
/* algun caracter llegue                                               */
/***********************************************************************/
unsigned char sci_read()
{
  //-- Esperar hasta que se reciba un dato
  while (RCIF==0);
  
  return RCREG;
}

/********************************************/
/* Enviar un byte por el SCI                */
/********************************************/
void sci_write(unsigned char dato)
{
  //-- Esperar a que Flag de lista para transmitir se active
  while (TXIF==0);
    
  //-- Hacer la transmision
  TXREG=dato;
}

void sci_cad(unsigned char *cad)
{
  unsigned char i=0;

  while (cad[i]!=0) {
    sci_write(cad[i]);
    i++;
  }
}


/******************************/
/* Sacar el menu de opciones  */
/******************************/
void menu(void)
{
  //-- Nota: Si se prueba desde el Hyperterminal de Windows, posiblemente
  //-- Haya que anadir el caracter '\r' al final de cada linea para
  //-- verlo correctamente
  sci_cad("Skyled\n");
  sci_cad("----\n");
  sci_cad("1.- Led ON\n");
  sci_cad("2.- Led OFF\n");
  sci_cad("Opcion? ");
}

/*********************************/
/* Programa principal            */
/*********************************/
void main(void)
{
  unsigned char c;

  //-- Puerto B de salida
  TRISB=0;

  //-- Configurar las comunicaciones serie
  sci_conf();
  
  //-- Sacar el menu
  menu();
  
  while(1) {
    //-- Esperar a que llegue opcion del usuario
    c=sci_read();

    //-- Segun la tecla pulsada...
    switch(c) {
      case '1':  //-- Encender led
        LED=1; 
        break;
      case '0':  //-- Apagar led
        LED=0;
        break;
    }
  }
}

