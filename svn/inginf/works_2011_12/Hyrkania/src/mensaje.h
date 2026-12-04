#ifndef MENSAJE_H
#define MENSAJE_H

#include <objdibujable.h>


/** Clase Mensaje: Define los mensajes de texto en pantalla
    Hereda de la clase ObjDibujable  */

class Mensaje: public ObjDibujable
{
public:

    Mensaje(int x, int y, int tipo,vector<ObjDibujable*>* mundo);  // Constructor Mensaje
    void DibujaGL() const;                                         // Encargada de dibujar los objetos de la clase

};

#endif // MENSAJE_H
