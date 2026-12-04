/*****************************************************************************/
/* RoboTren-basico.c  Octubre-2009                                           */
/*---------------------------------------------------------------------------*/
/* CEIEC. Centro de Innovacion Experimental del Conocimiento.                */
/* Universidad Francisco de Vitoria                                          */
/*---------------------------------------------------------------------------*/
/* Juan Gonzalez. CEIEC                                                      */
/*---------------------------------------------------------------------------*/
/* Algoritmo de seguimiento de una linea negra para el Skybot                */
/*   Casos          Accion                                                   */
/*   Negro-nebro    recto                                                    */
/*   Blanco-negro   Derecha                                                  */
/*   Negro-blanco   izquierda                                                */
/*   Blanco-blanco   Stop                                                    */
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

#define NEGRO  1
#define BLANCO 0

unsigned char sensor_izq, sensor_der; 
void main(void)
{
  //-- Configurar puerto B
  TRISB=0xE1;

  //-- Inicialmente robot parado
  PORTB=STOP;
  
  for (;;) {
    //-- Muestrear el valor de los sensores y almacenarlos
    //-- en variables
    sensor_izq = SIZQ;
    sensor_der = SDER;

    //-- Actuar segun el caso
    if (sensor_izq==NEGRO && sensor_der==NEGRO)
      PORTB = AVANZA;
    else if (sensor_izq==BLANCO && sensor_der==NEGRO)
      PORTB = DERECHA;
    else if (sensor_izq==NEGRO && sensor_der==BLANCO)
      PORTB= IZQUIERDA;
    else
      PORTB = STOP;
  }
}

