#ifndef GEMA_H
#define GEMA_H

#include <objdibujable.h>


/** Clase Gema: Define las gemas que gana/pierde el heroe
    Hereda de la clase ObjDibujable  */

class Gema: public ObjDibujable
{
public:

    Gema(int x, int y, vector<ObjDibujable*>* mundo);  // Constructor Gema

    void DibujaGL() const;                             // Encargada de dibujar los objetos de la clase

    void eliminar();                                   // Elimina de la pantalla la gema cuando el heroe la consigue

    int ancho;                                         // Ancho del corazoncito
    int alto;                                          // Alto del corazoncito
};

#endif // GEMA_H
