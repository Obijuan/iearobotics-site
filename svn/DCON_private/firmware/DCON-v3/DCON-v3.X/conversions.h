//***********************************************************************
//*  Funciones de conversion de datos y manipulacion de bits
//***********************************************************************

#ifndef CONVERSIONS_H
#define	CONVERSIONS_H

#ifdef	__cplusplus
extern "C" {
#endif

//-- Digito invalido
#define INVALID 255

//-- Prototipo de funciones
unsigned char bin2hex1(unsigned char bin);
void bin2hex4(unsigned int bin, unsigned char *hex);
unsigned char hex2bin(unsigned char dig);
unsigned char ascii2bin(unsigned char num[]);
unsigned int ascii2int(unsigned char num[]);
unsigned char valcar(unsigned int valor, char ncar);
unsigned char valbit(unsigned char valor, char nbit);

#ifdef	__cplusplus
}
#endif

#endif	/* CONVERSIONS_H */

