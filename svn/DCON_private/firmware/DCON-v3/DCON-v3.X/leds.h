//***********************************************************************
//*  Funciones de acceso a los leds y generacion de secuencias
//***********************************************************************

#ifndef LEDS_H
#define	LEDS_H

#ifdef	__cplusplus
extern "C" {
#endif

//-- Prototipos de funciones
void leds(unsigned int dato);
void secuencia_leds_parpadeo(unsigned int tic);
void secuencia_leds_8(unsigned int tic);
void secuencia_leds_doble_giro_cruce(unsigned int tic);
void secuencia_leds_doble_giro(unsigned int tic);
void secuencia_leds_giro_horario(unsigned int tic);
void secuencia_leds_giro_antihorario(unsigned int tic);


#ifdef	__cplusplus
}
#endif

#endif	/* LEDS_H */

