#ifndef WALL_H
#define WALL_H

#include "objectgl.h"

//!Clase Muro.

class Wall : public ObjectGL
{
public:

    //!Constructor.
    /*!\param x Coordenada x del centro geométrico del muro.
       \param y Coordenada x del centro geométrico del muro.
       \param width Anchura del muro.
       \param height Altura del muro.
       \param *world Vector de punteros ObjectGL donde se guardará el muro.
      */
         Wall(int x, int y, int width, int height, vector<ObjectGL*>* world);

     //!Destructor.
         ~Wall(){}

     //!\brief Dibuja el muro.
         void drawGL() const;

};

#endif // WALL_H
