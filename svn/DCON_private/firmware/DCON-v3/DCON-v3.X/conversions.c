#include "conversions.h"

//**************************************************************************
//---      FUNCIONES DE CONVERSION DE DATOS                       ----------
//**************************************************************************


//-----------------------------------------------------------------------
//--  Convertir un numero binario (entre 0 - 15) a su digito ascii
//--  hexadecimal correspondiente
//--  Ej.  10 --> 'A'
//--  Ej.  9 ---> '9'
//--  Ej.  15 --> 'F'
//-----------------------------------------------------------------------
unsigned char bin2hex1(unsigned char bin)
{
  //-- Capar el numero. Quedarse solo con los 4 bits de menor peso
  //-- Ahora bin es un numero entre 0 - 15
  bin = bin & 0xF;

  if (bin <= 9)
      return bin + '0';
  else
      return bin -10 + 'A';

}

//----------------------------------------------------------------------
//-- Convertir un numero binario de 16 bits a una cadena de 4 digitos
//-- ascii hexadecimales
//--  Ej.  0xABCD ---> "ABCD"
//--  Ej.  0x123F ---> "123F"
//-----------------------------------------------------------------------
void bin2hex4(unsigned int bin, unsigned char *hex)
{
  unsigned char i;

  for (i = 0; i < 4; i++) {
    hex[3-i] = bin2hex1(bin & 0x000F);
    bin = bin >> 4;
  }

}

//--------------------------------------------------------------------
//-- Convertir un digito ascii hexadecimal a binario
//--   Ej.  'A' --> 10
//--------------------------------------------------------------------
unsigned char hex2bin(unsigned char dig)
{
    if (dig>='0' && dig<='9')
      return dig-'0';

    if (dig>='A' && dig<='F')
      return dig-'A'+10;

    //-- Digito invalido. Aqui no deberia llegar
    return INVALID;
}

//-------------------------------------------------------------------------
//-- Convertir una cadena ASCII hexadecimal de 2 DIGITOS
//-- en un numero binario de 8 bits
//--  Ej.  "FF" --> 0xFF
//--  Ej.  "08" --> 0x08
//-------------------------------------------------------------------------
unsigned char ascii2bin(unsigned char num[])
{
  return hex2bin(num[0]) << 4 | hex2bin(num[1]);
}


//--------------------------------------------------------------------
//-- Convertir una cadena ASCII hexadecimal de 4 DIGITOS en un numero
//-- binario de 16 bits
//--
//--  Ej.  "ABCD" --> 0xABCD
//--  Eu.  "01FF" --> 0x01FF
//--------------------------------------------------------------------
unsigned int ascii2int(unsigned char num[])
{
  return hex2bin(num[0]) << 12 |
         hex2bin(num[1]) << 8  |
         hex2bin(num[2]) << 4  |
         hex2bin(num[3]);
}

//*********************************************************************
//-----   FUNCIONES DE LECTURA DE BITS                            -----
//*********************************************************************


//------------------------------------------------------------------------
// Retorna el valor del digito hexadecimal indicado (4 bits)
// Ej.  valcar(0xABCD, 0) = D
//      valcar(0xABCD, 1) = C
//      valcar(0xABCD, 2) = B
//      valcar(0xABCD, 3) = A
//--
//-- ENTRADAS:
//--    valor: Numero de 16 bits el que extraer el caracter (4 bits)
//--    ncar:  Numero de caracter (0, 1, 2, 3)
//-------------------------------------------------------------------------
unsigned char valcar(unsigned int valor, char ncar)
{
  //-- Cada caracter son 4 bits. Hay que rotar ncar*4 bits a la derecha
  //-- para obtener el caracter en los 4 bits menos significativos
  ncar = ncar << 2;  //-- Multiplicar por 4

  //-- Rotar a la derecha, truncar y devolver el caracter
  return (valor >> ncar) & 0x000F;
}

//--------------------------------------------------------------------
//-- Devolver el valor del bit indicado
//--  Ej. valbit(0x08, 3) = 1
//--  Ej. valbit(0x08, 2) = 0
//--
//-- ENTRADAS:
//--    valor:  Numero de 8 bits
//--    nbit :  Numero del bit (0, 1, 2, 3, 4, 5, 6, 7)
//---------------------------------------------------------------------
unsigned char valbit(unsigned char valor, char nbit)
{
  //-- Rotar el valor nbits hacia la derecha para dejar el bit
  //-- seleccionado en la posicion menos significativa
  //-- Poner todos los bits a 0 salvo el de menor peso
  return (valor >> nbit) & 0x01;
}
