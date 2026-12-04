//***********************************************************************
//*  Funciones y definiciones para el conversor D/A   AD5410
//***********************************************************************

#ifndef CHIP_AD5410_H
#define	CHIP_AD5410_H

#ifdef	__cplusplus
extern "C" {
#endif

//-- Definiciones para el conversor D/A AD5410
#define AD5410_DATA  0x01  //-- Registro de datos
#define AD5410_CTRL  0x55  //-- Registro de control
#define AD5410_RST   0x56  //-- Registro de reset

//-- Valores para el registro de control
#define AD5410_CONF_0_20   0x3006  //-- Salida 0-20ma
#define AD5410_CONF_4_20   0x3005  //-- Salida 4-20ma
#define AD5410_CONF_0_24   0x3007  //-- Salida 0-24ma

//-- Prototipos de las funciones
void ad5410_write(unsigned char addr, unsigned int data);
void ad5410_ini();

#ifdef	__cplusplus
}
#endif

#endif	/* CHIP_AD5410_H */

