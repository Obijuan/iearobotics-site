/*****************************************************************************/
/* behaviour1.c  July-2010                                                   */
/*---------------------------------------------------------------------------*/
/*---------------------------------------------------------------------------*/
/*  Juan Gonzalez <juan@iearobotics.com>                                     */
/*  Andres Prieto-Moreno <andres@iearobotics.com>                            */
/*---------------------------------------------------------------------------*/
/*  LICENCIA GPL                                                             */
/*****************************************************************************/

//-- Especificar el pic a emplear
#include <pic16f876a.h>
#include "servos.h"
#include "oscillator-pyn.h"
#include "timer2.h"

#define PULSADOR RA2  //-- Skycube 

//-- Constantes para determinar si pulsador esta apretado o no
#define ON       0
#define OFF      1


/***********************************************************************/
/*  PARAMETROS DE LAS OSCILACIONES. MODIFICABLES POR EL USUARIO        */
/***********************************************************************/
//-- Mas documentacion en el fichero oscillator-pyn.h

//-- Velocidad de fase
#define INC 4

//--Fase inicial de los servos (en grados) (0-360)
#define FASE0 0

//-- Correspondencia entre servos virtuales y reales
//-- Cambiarlo segun el conexionado del robot y el numero de modulos usados
//-- El '0' inicial se ignora
//-- Servos virtuales:            1  2  3  4  5  6  7  8
//-- '0' significa NO-USADO
__code unsigned char v[9]={0,            3, 8, 2, 0, 0, 0, 0, 0};

//-- Amplitudes para los diferentes estados:
//--               ADELANTE, ATRAS, ROT1, 
__code int Av[]  = {  30,  40,    20,    };
__code int Ah[]  = {   0,   0,    20,    };
__code int DFv[] = {-125, -125,   180,   };
__code int DFvh[]= {   0,    0,   90,    };
__code int inc[] = {   7, -7,   -7,    };

//-- Automata de control del comportamiento
#define ADELANTE 0
#define ATRAS    1
#define ROTAR    2

//-- Numero de ciclos transcurridos
extern unsigned char ciclos;

/*******************************************************/
/* RUTINA DE ATENCION A LAS INTERRUPCIONES             */
/*******************************************************/
void intr(void) interrupt 0
{
  //---------------------------------------------------------------
  //-- Rutina de servicio del timer0 para actualizar las senales
  //-- de PWM
  //-----------------------------------------------------------
  if (T0IF==1)
    servos_intr();
}


//----------------------------
//- Comienzo del programa  
//----------------------------
void main(void)
{
  //-- m indica el estado
  unsigned char m=ADELANTE;

  //-- Inicializacion del modulo de servos
  servos_init();

  //-- Inicializar timer2
  timer2_init();

  //-- Inicializar los osciladores
  oscillator_pyn_init(Av[m],Ah[m],DFv[m],0,DFvh[m],FASE0,0);

  //-- Habilitar Interrupciones
  GIE=1;

  //-- Configurar el pulsador usado. Segun la tarjeta se hara una cosa u otra
  ADCON1=0x06; //-- Configurar RA0 como entrada digital
  TRISA0 = 1;  //-- RA0 como entrada

  //----------------------
  //-- Bucle principal
  //----------------------
  while (1) {

    //-- Refrescar osciladores
    oscillator_calculate(inc[m]);

    //-- Automata de control del comportamiento
    switch(m) {

      //-- El robot se esta moviento hacia adelante
      case ADELANTE:

        //-- Bumper activado: cambiar hacia estado ATRAS
        if (RA2==ON || RA1==ON) {
          m=ATRAS;
          oscillator_pyn_init(Av[m],Ah[m],DFv[m],0,DFvh[m],FASE0,0);
        }
        break;
            
      case ATRAS:
        //-- Process the timeout.. then go to the next state!
        if (ciclos>2) {
          m=ROTAR;
          oscillator_pyn_init(Av[m],Ah[m],DFv[m],0,DFvh[m],FASE0,0);
        }
        break;

      case ROTAR:
        //-- Process the timeout... then go to the next state!
        if (ciclos>2) {
          m=ADELANTE;
          oscillator_pyn_init(Av[m],Ah[m],DFv[m],0,DFvh[m],FASE0,0);
        }
        break;
            
    }
      //-- Esperar un tiempo antirrebotes
      //timer2_delay(20);
    
  } 
    
}

