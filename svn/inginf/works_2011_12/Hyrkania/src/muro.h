#ifndef MURO_H
#define MURO_H

#include <objdibujable.h>


/** Clase Muro: Define los muros de cada mapa en la pantalla
    Hereda de la clase ObjDibujable  */

class Muro : public ObjDibujable
{
public:

        Muro(int x, int y, int ancho, int alto, vector<ObjDibujable*>* mundo);  // Constructor Muro
        void DibujaGL() const;                                                  // Encargada de dibujar los objetos de la clase
};

#endif // MURO_H
