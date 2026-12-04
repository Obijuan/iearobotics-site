#include <stdio.h>
#include <unistd.h>

#define flushall() fflush(NULL)

#define NUM_PORTS       10             // Número máximo de puertos paralelos lp0->lp9
#define MAXPATHLEN      1024           // Longitud máxima del PATH para los archivos

#define PIC16C84        0							// Tipo de PIC

#define OPT_QUIET       0x0001  // Diferentes modos de operacion
#define OPT_VERIFY      0x0002
#define OPT_DEBUG       0x0004

#define MAXPICSIZE 65535 // Tamaño máximo del PIC

// Funciones implementadas en intelHex.c
int readihex(FILE *fp, unsigned int *mem, int *min, int *max,
             unsigned int *b_addr, unsigned int *b_size, unsigned int *nbloq);
int writeihex16( FILE *, unsigned int *, int, int );
int writeiend16( FILE * );
