/*****************************************************************************/
/* RoboTren-multi.c  Octubre-2009                                            */
/*---------------------------------------------------------------------------*/
/* CEIEC. Centro de Innovacion Experimental del Conocimiento.                */
/* Universidad Francisco de Vitoria                                          */
/*---------------------------------------------------------------------------*/
/* Andres Álvarez Skinner. CEIEC                                             */
/* Juan Gonzalez. CEIEC                                                      */
/*---------------------------------------------------------------------------*/
/* El Skybot siguiendo una linea mediante tres algoritmos diferentes:        */
/*  -Interior de la linea                                                    */
/*  -Exterior derecho de la linea                                            */
/*  -Exterior izquierdo de la linea                                          */
/*                                                                           */
/* La seleccion se hace mediante el pulsador de test. Cada vez que se aprieta */
/* se pasa al algoritmo siguiente                                            */
/* La PLACA freeleds se puede conectar al PUERTO C, para ver el programa     */
/* seleccionado                                                              */
/*---------------------------------------------------------------------------*/
/* Es un programa derivado de linea.c, desarrollado por                      */
/*  Andres Prieto-Moreno <andres@ifara.com>                                  */
/*  Juan Gonzalez <juan@iearobotics.com>                                     */
/*  Javier Valiente <jvaliente@ifara.com>                                    */
/*---------------------------------------------------------------------------*/
/*  LICENCIA GPL                                                             */
/*****************************************************************************/

//-- Especificar el pic a emplear
#include <pic16f876a.h>

//-- Definiciones para los motores. Estos valores define
//-- los movimientos del robot
#define   AVANZA     0x1C
#define   ATRAS      0x16
#define   IZQUIERDA  0x1E 
#define   DERECHA    0x14 
#define   STOP       0x00

//-- Indicar la situacion de los sensores
#define SIZQ  RB7
#define SDER  RB6

//-- Indicar la situacion de los bumpers
#define BMPIZQ RA2
#define BMPDER RA1

//-- Indicar la situacion del pulsador de pruebas
#define PULS RB0

//-- Valor inicial del TMR0 para realizar una pausa de 10ms
//-- Divisor del prescar a 256
#define T0INI 61

//-- Estado de los sensores
#define NEGRO  1
#define BLANCO 0

//-- Estado de los bumpers
#define BUMPER_ON    1
#define BUMPER_OFF   0


/******************************/
/* Hacer una pausa de 10ms    */
/******************************/
void pausa_10ms()
{
  //-- Dar valor inicial del timer
  TMR0=T0INI;
 
  //-- Flag de interrupcion a cero
  T0IF=0;

  //-- Esperar a que transcurra 1ms
  while(T0IF==0);

}

//-- Estado de los sensores
unsigned char sensor_izq, sensor_der;

//-- Estado de los bumpers
unsigned char bumper_izq, bumper_der;

//-- Estado del pulsador de pruebas
unsigned char pulsador=1, pulsadorOLD=1;

//-- Seleccion del algoritmo
unsigned char programSelect=0;

void main(void)
{
  //-- Configurar puerto B
  TRISB=0xE1;

  //-- Configurar puerto A
  TRISA=0xFF;

  //-- Configurar puerto C
  //-- Para Depurar
  TRISC=0x00;

  //-- Configurar el puerto A como digital
  ADCON1=0x0E;

  //-- Inicialmente robot parado
  PORTB=STOP;

  //-- Debug
  PORTC=0xFF;

  //----- Configuracion timer 0 para hacer pausas
  //-- Se usan para los antirrebotes del pulsador
  //-- de pruebas
  T0CS=0; PSA=0;
  //-- Presscaler a 256
  PS2=1; PS1=1; PS0=1;


  //-- Bucle principal
  for (;;) {
    //-- Muestrear el valor de los sensores y almacenarlos
    //-- en variables
    sensor_izq = SIZQ;
    sensor_der = SDER;

    //-- Muestrear el valor de los bumpers y almacenarlos  
    //-- en variables
    bumper_izq = BMPIZQ;
    bumper_der = BMPDER;

    //-- Muestrear el valor del pulsador y almacenarlo
    //-- en una variable
    pulsador = PULS;

    //-- Si pulsador "soltado" cambiamos de algoritmo
    if (pulsador==1 && pulsadorOLD==0) {
      if (programSelect==2)
        programSelect=0;
      else
        programSelect++;

      //Retraso de 10ms para eliminar rebotes
      pausa_10ms();
    }
    //-- Guardar estado actual del pulsador
    pulsadorOLD = PULS;


    switch(programSelect) {
      case 0: //-- Seguir una linea negra por el interior
        //-- Los bumpers tienen prioridad sobre los sensores
        if (bumper_izq==BUMPER_ON || bumper_der==BUMPER_ON)
          PORTB=STOP;
        //-- Si ningun bumper activado, entonces comprobar los sensores
        else if (sensor_izq==NEGRO && sensor_der==NEGRO)
          PORTB = AVANZA;
        else if (sensor_izq==BLANCO && sensor_der==NEGRO)
          PORTB = DERECHA;
        else if (sensor_izq==NEGRO && sensor_der==BLANCO)
          PORTB= IZQUIERDA;
        else
          PORTB = STOP;
        break;

      case 1: //-- Seguir una linea negra por fuera
        //-- Los bumpers tienen prioridad sobre los sensores
        if (bumper_izq==BUMPER_ON || bumper_der==BUMPER_ON)
          PORTB=STOP;
          //-- Si ningun bumper activado, entonces comprobar los sensores
        else if (sensor_izq==NEGRO && sensor_der==BLANCO)
          PORTB = AVANZA;
        else if (sensor_izq==NEGRO && sensor_der==NEGRO)
          PORTB = DERECHA;
        else if (sensor_izq==BLANCO && sensor_der==BLANCO)
          PORTB= IZQUIERDA;
        else
          PORTB = STOP;
        break;

      case 2: //-- Seguir una linea negra por dentro
        //-- Los bumpers tienen prioridad sobre los sensores
        if (bumper_izq==BUMPER_ON || bumper_der==BUMPER_ON)
          PORTB=STOP;
          //-- Si ningun bumper activado, entonces comprobar los sensores
        else if (sensor_izq==BLANCO && sensor_der==NEGRO)
          PORTB = AVANZA;
        else if (sensor_izq==BLANCO && sensor_der==BLANCO)
          PORTB = DERECHA;
        else if (sensor_izq==NEGRO && sensor_der==NEGRO)
          PORTB= IZQUIERDA;
        else
          PORTB = STOP;
        break;
        break;
    }

  //-- Para placa de LEDS, depuracion de codigo
  PORTC=programSelect;
  }

}

