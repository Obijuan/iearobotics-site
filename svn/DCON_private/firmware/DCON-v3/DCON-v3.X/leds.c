//***********************************************************************
//*  Funciones de acceso a los leds y generacion de secuencias
//***********************************************************************

#include "leds.h"
#include "dcon_pins.h"

//-----------------------------------------------------------------------------
// Enviar un dato a los leds
//
//  Estan conectados a las salidas de un registro de 16 bits, de carga
//  serie:
//   LCLK: Reloj flanco de subida.
//   LSER: Entrada serie
//   LTCH: Latch leds
//-----------------------------------------------------------------------------
void leds(unsigned int dato)
{
  unsigned char cont = 0;

  //-- Activar latch, para que no actuar sobre los leds hasta que
  //-- los registros esten cargados
  LLTH=0;

  //-- Cargar estado de los leds en los registros
  //-- Son 2 registros de 8 bits conectados en serie, que equivalen a
  //-- uno de 16 bits
  for(cont=0; cont<16; cont++) {
    LCLK = 0;
    LSER = dato & 0x01;   //-- Colocar siguiente bit
    LCLK = 1;		          //-- Flanco de reloj: reg. captura bit
    dato >>= 1;           //-- Desplazar a la derecha para obtener el
                          //-- Siguiente bit
  }
  LLTH=1;		     // Latch a cero.
}

//*******************************************************************
//---   FUNCIONES DE GESTION DE LAS SECUENCIAS DE LEDS
//*******************************************************************

void secuencia_leds_parpadeo(unsigned int tic)
{
  static unsigned int estado = 0xFFFF;

  leds(estado);

  if ((tic % 4)==0)
    estado = estado ^ 0xFFFF;
}

void secuencia_leds_8(unsigned int tic)
{
  static unsigned int estado = 0x5555;

  leds(estado);

  if (tic == 0 | tic == 8)
    estado = estado ^ 0xFFFF;

}

void secuencia_leds_doble_giro_cruce(unsigned int tic)
{
  static unsigned int led1 = 0;
  static unsigned int led2 = 0;

  if (tic == 0) {
    led1 = 0x0001;
    led2 = 0x8000;
  }

  leds(led1 | led2);

  led1 = led1 << 1;
  led2 = led2 >> 1;
}

void secuencia_leds_doble_giro(unsigned int tic)
{
  static unsigned int estado = 0;

  if (tic == 0) estado = 0x0101;
  if (tic == 8) estado = 0x0101;

  //-- Mostrar estado actual en leds
  leds(estado);

  //-- Obtener siguiente estado
  estado = estado << 1;
}

void secuencia_leds_giro_horario(unsigned int tic)
{
  static unsigned int estado = 0;

  //-- Inicializar estado
  if (tic == 0) estado = 0x8000;

  //-- Mostrar estado actual en leds
  leds(estado);

  //-- Obtener siguiente estado
  estado = estado >> 1;
}

void secuencia_leds_giro_antihorario(unsigned int tic)
{
  static unsigned int estado = 0;

  //-- Inicializar estado
  if (tic == 0) estado = 1;

  //-- Mostrar estado actual en leds
  leds(estado);

  //-- Obtener siguiente estado
  estado = estado << 1;
}
