/*****************************************************************************/
/* test-P8.c  Enero-2010                                                     */
/*---------------------------------------------------------------------------*/
/* Ejemplo de movimiento de un robot de 8 modulos del grupo cabecep-cabeceo  */
/* Se ha probado con el robot Cube Revolutions:                              */
/* http://www.iearobotics.com/wiki/index.php?title=Cube_Revolutions          */
/*---------------------------------------------------------------------------*/
/*  Juan Gonzalez <juan@iearobotics.com>                                     */
/*  Andres Prieto-Moreno <andres@iearobotics.com>                            */
/*---------------------------------------------------------------------------*/
/*  LICENCIA GPL                                                             */
/*****************************************************************************/

//-- Especificar el pic a emplear
#include <pic16f876a.h>
#include "servos.h"
#include "libsci.h"

//-- Identificadores de los servicios
#define SID   'I'   // Servicio de identificacion (0x49)
#define SPING 'P'   // Servicio de PING (0x50)
#define SPOS  'W'   // Servicio de Posicionamiento (0x57)
#define SENA  'E'   // Servicio de Habilitacion (0X45)

//-- Identificadores para la respuesta
#define RPING 'O'   // Respuesta al Servicio de PING (0x4F)
#define RSI	  'I'   // RSI. Codigo de respuesta del servicio de identificacion

//----- Datos devueltos por el servicio de identificacion
#define IS  0x30    // IS. Identificacion del servidor
#define IM  0x30    // IM. Identificacion del microcontrolador
#define IPV 0x11    // IPV. SKYPIC v1
 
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

/****************************/
/* Servicios del servidor   */
/****************************/

// Servicio PING
void serv_ping() {
  sci_write(RPING);
}

// Servicio de Identificacion
void serv_id() {
  sci_write(RSI);
  sci_write(IS);
  sci_write(IM);
  sci_write(IPV);
}

void serv_pos() {
  unsigned char servo;
  unsigned char pos;
  
  // Leer el número de servo
  servo = sci_read();  // leer el servo
  
  // Leer la posicion del servo
  pos=sci_read();
  
  servos_set_raw(servo-1,0xFF-pos);
}


void serv_ena() {
  unsigned char mask;

  mask = sci_read();
  servos_enable_mask(mask);
}

//-- Realizar una pausa mediante espera activa
void pausa(unsigned int retraso)
{
  while (retraso>0) {
    retraso--;
  }  
}


//----------------------------
//- Comienzo del programa  
//----------------------------
void main(void)
{
  unsigned char c;
  unsigned char bumpers, bumpers_old;
    
  //-- Inicializacion del modulo de servos
  servos_init();

  //-- Configurar puerto A para trabajar con los bumpers
  TRISA = 0xFF;
  ADCON1=0x0E;

  //-- Leer el estado inicial de los bumpers
  bumpers = PORTA & 0x06;
  bumpers_old = bumpers;

  //-- Configurar el puerto serie
  sci_conf();
    
  //-- Habilitar Interrupciones
  GIE=1;

  //----------------------
  //-- Bucle principal
  //----------------------
  while (1) {

    //-- Eventos del puerto serie
    if (RCIF==1) {
      c = sci_read();

      switch (c) {
        case SPING: // servicio SPING
          serv_ping();
          break;
        case SID: // Servicio de identificacion
          serv_id();
          break;
        case SPOS: // Servicio de posicion
          serv_pos();
          break; 
        case SENA: // Servicio de activacion de motores
          serv_ena();
          break;
      }
    }

    //-- Eventos de los bumpers
    bumpers = PORTA & 0x06;
    if (bumpers!=bumpers_old) {  //-- Hay cambio de estado
      sci_write('B');
      sci_write((bumpers>>1)+'0');

      //-- Antirrebotes...
      pausa(800);
      bumpers_old=bumpers;
    }
      
  }
    
}







