#ifndef SPACESHIP_H
#define SPACESHIP_H
#include "objectgl.h"

//!Clase Nave.
class SpaceShip : public ObjectGL
{
public:

    //!Constructor.
    /*!\param x Coordenada x del centro geométrico de la Nave.
       \param y Coordenada x del centro geométrico de la Nave.
       \param width Anchura de la Nave.
       \param height Altura de la Nave.
       \param *world Vector de punteros ObjectGL donde se guardará.
      */
         SpaceShip(int x, int y, vector<ObjectGL*>* world);

         //!\brief Destructor.
         ~SpaceShip(){}

         /*!\brief Manejo de la Nave a través del teclado.
             La tecla A decrementa el valor de la x y la D la incrementa.
             La tecla W llama a la función disparar del bonus correspondiente.
           */
         void pressedKey(unsigned char );

         //!\biref Dibuja la Nave.
         void drawGL() const ;

         /*!\brief Devuele la posición en el eje x de la nave
            \return Posición en el eje x.
         */
         int Getx(){return x;}

};

#endif // SPACESHIP_H
