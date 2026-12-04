#ifndef VIDAS_H
#define VIDAS_H

#include <objdibujable.h>


/** Clase Vidas: Gestiona los objetos de vida, corazones, en el juego.
    Hereda de la clase ObjDibujable  */

class Vidas : public ObjDibujable
{
public:

    Vidas(int x, int y, vector<ObjDibujable*>* mundo);  // Constructor Vidas

    void DibujaGL() const;                              // Encargada de dibujar los objetos de la clase

    void eliminar();                                    // Elimina las vidas

    int ancho; //Lo que ocupa el corazoncito
    int alto;
};

#endif // VIDAS_H
