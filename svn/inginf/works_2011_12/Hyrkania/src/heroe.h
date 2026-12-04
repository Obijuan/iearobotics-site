#ifndef HEROE_H
#define HEROE_H

#include <string>
#include <iostream>
#include <objdibujable.h>
#include <GL/glut.h>

using namespace std;


/** Clase Heroe: Gestiona al heroe, su estado, su movimiento, colisiones...
    Hereda de la clase ObjDibujable  */

class Heroe : public ObjDibujable
{
public:

    Heroe(int x, int y, vector<ObjDibujable*>* mundo);  // Constructor Heroe

    void pressedKey(unsigned char );                    // Gestiona el movimiento por teclado del heroe, el disparo, las colisiones con los objetos del mundo
    void DibujaGL() const;                              // Encargada de dibujar los objetos de la clase
    void eliminar();                                    // Se encarga de cambiar el estado del heroe, y de eliminarlo, si está muerto
    bool getEstadoHeroe();                              // Indica el estado del heroe (vivo o muerto)
    void getXYMira(int &, int &,int &);                 // Obtiene los parámetros de héroe, coordenadas espaciales y dirección en la que mira (x,y,h_mira)

    bool estas_vivo;                                    // Indica el estado del heroe. Si muere -> estas_vivo = false
    int h_mira;                                         // Marca hacia donde mira el héroe ( 0 - 3 ) en sentido agujas del reloj

                //-----___0___-----//
                //-----|     |-----//
                //---3-|     |-1---//
                //-----|_____|-----//
                //--------2--------//
};

#endif // HEROE_H
