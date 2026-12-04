/*****************************************************************************/
/* Robot-mensajero.c  Octubre-2009                                           */
/*---------------------------------------------------------------------------*/
/* CEIEC. Centro de Innovacion Experimental del Conocimiento.                */
/* Universidad Francisco de Vitoria                                          */
/*---------------------------------------------------------------------------*/
/* Juan Gonzalez. CEIEC                                                      */
/*---------------------------------------------------------------------------*/
/*  Robot Mensajero. Envío de mensajes u objetos entre dos puntos. Para      */
/*  Iniciar el envio hay que pulsar un bumper. Luego el robot usa el         */
/*  Algoritmo de seguir la linea por el interior para llegar al otro extremo */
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
unsigned char sensor_izq, sensor_der;

void seguir_linea()
{

  while (1) {
    //-- Muestrear el valor de los sensores y almacenarlos
    //-- en variables
    sensor_izq = SIZQ;
    sensor_der = SDER;

    //-- Comprobar los sensores
    if (sensor_izq==NEGRO && sensor_der==NEGRO)
      PORTB = AVANZA;
    else if (sensor_izq==BLANCO && sensor_der==NEGRO)
      PORTB = DERECHA;
    else if (sensor_izq==NEGRO && sensor_der==BLANCO)
      PORTB= IZQUIERDA;
    else {
      //-- Caso blanco, blanco: terminar
      PORTB = STOP;
      return;
    }
  }
}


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

  for (;;) {
      
    //-- Estado inicial: Robot parado esperando a que se pulse algun bumper
    PORTB=STOP;
    while(BMPIZQ==NO_PULSADO && BMPDER==NO_PULSADO);

    //-- Envio activado. Avanzar durante un tiempo
    PORTB=AVANZA;
    timer0_delay_long(50);

    //-- Comenzar a seguir linea, hasta llegar al caso blanco-blanco
    seguir_linea();
    PORTB=STOP;
  }

}

