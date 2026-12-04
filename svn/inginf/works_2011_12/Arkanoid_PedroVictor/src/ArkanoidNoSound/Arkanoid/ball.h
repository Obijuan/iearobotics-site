#ifndef BALL_H
#define BALL_H

#include "objectgl.h"

//!Clase Bola.

class Ball : public ObjectGL
{
public:

    //!Constructor.
    /*!\param x Coordenada x del centro geométrico de la bola.
       \param y Coordenada x del centro geométrico de la bola.
       \param n Velocidad de la bola.
       \param *world Vector de punteros ObjectGL donde se guardará.
      */

         Ball(int x, int y, int n, vector<ObjectGL*>* world);

         //!Destructor.
         ~Ball(){}

         //!\brief Dibuja la bola.
         void drawGL() const ;

         //!\brief Física de la bola.
         void simulate();

         /*!\brief Libera la bola a través del teclado.
             La barra espaciadora da un nuevo valor al ángulo de salida de la bola asi como
             velocidad teniendo en cuenta el módulo introducido.
           */
         void pressedKey(unsigned char);

         //!\brief Posiciona la bola en reposo encima de la Nave.
         void reinicio();

         //!\param vx Componente x de la velocidad.
         //!\param vy Componente y de la velocidad.
         double vx, vy;

         //!\param radius Radio de la bola.
         double radius;

         //!\param pos  pos=1 -> La bola permanece encima de la nave. pos=0 -> La bola se puede mover libremente.

         int pos;

         //!\param n Velocidad de la bola.
         int n;


};

#endif // BALL_H
