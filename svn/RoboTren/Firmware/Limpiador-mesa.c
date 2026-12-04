/*****************************************************************************/
/* Limpiador-mesa.c  Octubre-2009                                            */
/*---------------------------------------------------------------------------*/
/* CEIEC. Centro de Innovacion Experimental del Conocimiento.                */
/* Universidad Francisco de Vitoria                                          */
/*---------------------------------------------------------------------------*/
/* Juan Gonzalez. CEIEC                                                      */
/*---------------------------------------------------------------------------*/
/*  Robot Limpiador de mesa. El robot se mueve en linea recta por la         */
/*  superficie blanca hasta que alcanza el borde negro. Retrocede, gira a    */
/*  la derecha y repite. Si los bumpers se activan, el robot se orientara    */
/*  hacia el objeto. La prioridad es para los sensores. En cuanto lean negro */
/*  tiene que retroceder.                                                    */
/*---------------------------------------------------------------------------*/
/* Es un programa derivado de los ejemplos de Skybot, hechos por             */
/*  Andres Prieto-Moreno <andres@ifara.com>                                  */
/*  Juan Gonzalez <juan@iearobotics.com>                                     */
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

//-- Indicar la situacion del pulsador de pruebas
#define PULS RB0

//-- Valor inicial del TMR0 para realizar una pausa de 10ms
//-- Divisor del prescar a 256
#define T_10ms 61

//-- Valores para pausas largas
#define ESPERA_1s   100
#define ESPERA_1_5s 150
#define ESPERA_0_5s 050


void timer0_delay(unsigned char t0ini)
{
  //-- Dar valor inicial del timer
  TMR0=t0ini;
 
  //-- Flag de interrupcion a cero
  T0IF=0;

  //-- Esperar a que transcurra el tiempo indicado
  while(T0IF==0);
}


/*******************************************************/
/* Pausa                                               */
/* ENTRADA: duracion de la pausa en centesimas (10ms)  */
/*******************************************************/
void timer0_delay_long(unsigned int duracion)
{
  unsigned int i;

  for (i=0; i<duracion; i++)
    timer0_delay(T_10ms);
}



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

  //-- Configurar Timer 0
  //-- Modo temporizador
  T0CS=0; PSA=0;

  //-- Presscaler a 256
  PS2=1; PS1=1; PS0=1;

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

    //-- Los sensores tienen prioridad. Si se activan el robot se mueve
    //-- hacia atras
    if (sensor_izq==NEGRO || sensor_der==NEGRO) {
      PORTB=ATRAS;
      timer0_delay_long(ESPERA_1_5s);
      PORTB=DERECHA;
      timer0_delay_long(ESPERA_0_5s);
      PORTB=AVANZA;
    }


    //-- Los bumpers tienen prioridad sobre los sensores
    if (bumper_izq==PULSADO)
      PORTB=IZQUIERDA;
    else if (bumper_der==PULSADO)
      PORTB=DERECHA;
    else if (sensor_izq==BLANCO && sensor_der==BLANCO) 
      PORTB=AVANZA;

 
      
  }
}

