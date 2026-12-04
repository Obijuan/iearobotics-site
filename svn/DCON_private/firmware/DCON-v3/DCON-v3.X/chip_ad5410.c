#include "dcon_pins.h"
#include "chip_ad5410.h"

#include <delays.h>


//----------------------------------------------------------------
//--  Escritura en un registro del conversor AD5410
//--
//--  ENTRADAS:
//--    addr:  Direccion del registro. Pueden ser:
//--       AD5410_DATA:  Registro de datos
//--       AD5410_CTRL:  Registro de control
//--       AD5410_RST:   Reset
//--
//--    data: Dato a escribir (12 bits)
//-----------------------------------------------------------------
void ad5410_write(unsigned char addr, unsigned int data)
{
  unsigned char cont=0;
  unsigned char lapso=10;     //-- Pausa de 5 useg

  ALTH = 0;										//Latch a Cero

  //-- Enviar la direccion
  for (cont=0; cont<8; cont++) {

  	ACLK = 0;                //-- Relog a 0
  	Delay10TCYx(lapso);

    ASER = (addr & 0x80)==0 ? 0: 1;  //-- Enviar bit mas significativo
	  Delay10TCYx(lapso);

	  ACLK=1;									//-- Reloj a 1
	  Delay10TCYx(2*lapso);

	  addr = (addr << 1);		//-- Obtener siguiente bit
  }

  for(cont=0; cont<16; cont++)	{

  	ACLK = 0;
	  Delay10TCYx(lapso);

    ASER = (data & 0x8000)==0 ? 0: 1;
	  Delay10TCYx(lapso);

	  ACLK=1;
	  Delay10TCYx(2*lapso);

	  data = (data << 1);
	}

  //-- Abrir el latch para sacar el dato
  ALTH = 1;
}


//----------------------------------------------------
//-- Inicializacion del chip
//----------------------------------------------------
void ad5410_ini()
{
  ACLR=1;
  Delay10KTCYx(200);
  ACLR=0;
  Delay10KTCYx(200);

  //-- Reset
  ad5410_write(AD5410_RST, 1);
  Delay1KTCYx(200);

  //-- Configurar por defecto a 4-20ma
  ad5410_write(AD5410_CTRL, AD5410_CONF_4_20);

  //-- Poner a 0 salida
  Delay1KTCYx(200);
  ad5410_write(AD5410_DATA, 0);
}