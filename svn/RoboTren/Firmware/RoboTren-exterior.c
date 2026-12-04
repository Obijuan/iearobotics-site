/*****************************************************************************/
/* RoboTren-exterior.c  Octubre-2009                                         */
/*---------------------------------------------------------------------------*/
/* CEIEC. Centro de Innovacion Experimental del Conocimiento.                */
/* Universidad Francisco de Vitoria                                          */
/*---------------------------------------------------------------------------*/
/* Juan Gonzalez. CEIEC                                                      */
/* Andres Álvarez Skinner. CEIEC                                             */
/*---------------------------------------------------------------------------*/
/* Algoritmo de seguimiento del exterior de una linea negra para el Skybot   */
/*   Casos          Accion                                                   */
/*   Negro-blanco   recto                                                    */
/*   negro-negro   Derecha                                                   */
/*   blanco-blanco  izquierda                                                */
/*   Blanco-negro   Stop                                                     */
/*---------------------------------------------------------------------------*/
/* Si se activa alguno de los bumers, el robot se para                       */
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

//-- Estado de los bumpers
#define PULSADO    1
#define NO_PULSADO 0

//-- Estado de los sensores
#define NEGRO  1
#define BLANCO 0

//-- Variables
unsigned char sensor_izq, sensor_der, 
              bumper_izq, bumper_der;


/*********************************/
/* Programa principal            */
/*********************************/
void main(void)
{
  //-- Configurar puerto B
  TRISB=0xE1;

  //-- Configurar puerto A
  TRISA=0xFF;

  //-- Configurar el puerto A como digital
  ADCON1=0x0E;

  //-- Inicialmente robot parado
  PORTB=STOP;

  for (;;) {
    //-- Muestrear el valor de los sensores y almacenarlos
    //-- en variables
    sensor_izq = SIZQ;
    sensor_der = SDER;

    //-- Muestrear el valor de los bumpers y almacenarlos  
    //-- en variables
    bumper_izq = BMPIZQ;
    bumper_der = BMPDER;

    //-- Los bumpers tienen prioridad sobre los sensores
    if (bumper_izq==PULSADO || bumper_der==PULSADO)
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

  }
}

