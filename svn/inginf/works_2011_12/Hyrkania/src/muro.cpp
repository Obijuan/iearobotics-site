#include "muro.h"

/**
 * @brief Constructor de la clase Muro. Inicializa los parametros de la siguiente forma.
 * @param x: Posición inicial en el eje X
 * @param y: Posicion inicial en el eje Y
 * @param ancho, alto: indica las dimensiones ese muro.
 */
Muro::Muro(int x, int y, int ancho, int alto, vector<ObjDibujable *> *mundo):ObjDibujable("Muro",mundo)
{
         this->x=x;
         this->y=y;
         this->setHeight(alto);
         this->setWidth(ancho);
}


/**
 * @brief Funcion que dibuja los muros de la mazmorra, cada uno es un rectangulo con distintas dimensiones y posicion
 */
void Muro::DibujaGL() const {

         glPushMatrix();

         //Dibuja el Muro
         int xi,yi,xf,yf;
         this->getBoundaries(xi,yi,xf,yf);

         glColor3f(1,1,1);
                 glBegin( GL_QUADS );
                 glVertex2i(xi,yi);
                 glVertex2i(xi,yf);
                 glVertex2i(xf,yf);
                 glVertex2i(xf,yi);
                 glEnd();

         glPopMatrix(); //End drawing map
}
