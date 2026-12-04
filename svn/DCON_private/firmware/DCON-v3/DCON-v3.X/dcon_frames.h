//***********************************************************************
//*  TRAMAS DE COMUNICACION ENTRE LA DCON Y EL PC
//***********************************************************************
//--  Tramas fijas de 10 bytes  (todas son de 10 bytes)
//--  Todos los caracteres de las tramas (salvo la cabecera) son digitos
//--    ASCII hexadecimales: '0','1','2'...'9','A'-'F'.  Cualquier otro
//--    caracter se considera invalido y la trama sera rechazada
//--
//--  FORMATO:
//--      -> Campo 0, CABECERA:  ':'  (1 caracter)
//--      -> Campo 1, DIRECCION DCON  (2 caracteres)
//--      -> Campo 2, TIPO DE TRAMA (1 caracter)
//--           -> '3': Trama de lectura
//--           -> '6': Trama de escritura
//--
//--      -> Campo 3. DIRECCION REGISTRO (2 caracteres)
//--      -> Campo 4. VALOR (4 caracteres)
//--
//--       : dd f aa vvvv
//--
//--     Ejemplos de tramas validas:
//--
//--         :013000000
//--         :036040004
//--
//-------------------------------------------------------------------------

#ifndef DCON_FRAMES_H
#define	DCON_FRAMES_H

#ifdef	__cplusplus
extern "C" {
#endif

//---- FORMATO DE TRAMA ----
#define FRAME_HEADER  ':'   //-- Comienzo de trama
#define FRAME_READ    '3'   //-- Trama de lectura
#define FRAME_WRITE   '6'   //-- Trama de escritura

//---- Estado del automata receptor de tramas -----
#define RX_ESPERANDO_CABECERA  0
#define RX_DIR1  1 //-- Esperando caracter 1 de la direccion
#define RX_DIR2  2 //-- Esperando la direccion completa
#define RX_FUNC  3 //-- Esperando el tipo de trama
#define RX_REG1  4 //-- Esperando caracter 1 de la dir. del registro dcon
#define RX_REG2  5 //-- Esperando la dir. completa del registro
#define RX_VALOR 6 //-- Esperando el dato
    

#ifdef	__cplusplus
}
#endif

#endif	/* DCON_FRAMES_H */

