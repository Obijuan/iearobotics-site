//***************************************************************************
//--- FUNCIONES DE ACCESO A LOS REGISTRO DE LA DCON EN LA EEPROM
//***************************************************************************

#include <plib/EEP.h>
#include "dcon_regs.h"


//-------------------------------------------------------------
//-- Leer un registro DCON de la eeprom
//-- ENTRADAS:
//--   addr: Direccion del registro DCON a leer
//-- DEVUELVE:
//--   El valor de 16 bits del registro DCON seleccionado
//--------------------------------------------------------------
inline unsigned int dreg_eeprom_read(unsigned char addr)
{
  return (eeprom_read(addr << 1) << 8)    //-- Byte mayor peso, en addr*2
        | eeprom_read( (addr << 1) + 1);  //-- Byte menor peso, en addr*2 + 1
}

//-------------------------------------------------
//-- Almacenar un registro DCON en la eeprom
//-- ENTRADAS:
//--   addr: Direccion del registro DCON
//--   val:  valor de 16 bits a grabar
//--------------------------------------------------
inline void dreg_eeprom_write(unsigned char addr, unsigned int val)
{
  //-- Byte mas significativo en 2*addr
  eeprom_write( addr << 1, val >> 8);

  //-- Byte menos significativo en 2*addr + 1
  eeprom_write( (addr << 1) + 1, val & 0xFF);
}