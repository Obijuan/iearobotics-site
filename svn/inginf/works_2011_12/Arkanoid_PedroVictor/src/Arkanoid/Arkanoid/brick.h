#ifndef BRICK_H
#define BRICK_H

#include<objectgl.h>


//Ladrillo tipo 0 Color Blanco.
//Ladrillo tipo 1 Bonus vida extra.
//Ladrillo tipo 2 Bonus disparos.
//Ladrillo tipo 3 Bonus alarga la nave.
//Ladrillo tipo 4 Color Naranja.

//!Clase Ladrillo.

class Brick : public ObjectGL
{
public:

    //!Constructor.
    /*!\param x Coordenada x del centro geométrico del ladrillo.
       \param y Coordenada x del centro geométrico del ladrillo.
       \param width Anchura del ladrillo.
       \param *world Vector de punteros ObjectGL donde se guardará el ladrillo.
       \param height Altura del ladrillo.
       \param tipo Tipo de ladrillo:
       Tipo 0 Color Blanco.
       Tipo 1 Bonus vida extra.
       Tipo 2 Bonus disparos.
       Tipo 3 Bonus alarga la nave.
       Tipo 4 Color Naranja.
      */

      Brick(int x, int y, int width, int height, vector<ObjectGL*>* world, int tipo);

      //!Destructor.
      ~Brick(){}

      //!\biref Dibuja el ladrillo.
      void drawGL() const;

      //!\brief Elimina el ladrillo.
      //!Para ello pone a 0 sus coordenadas y dimensiones.
      void eliminar();

      /*!Devuelve un '1' para contabilizarlo en el main. Después notBrick toma
        el valor '0' de nuevo para que esta cuenta solo se realice una vez.
        \brief Función que comprueba si el ladrillo ha sido destruido.
        \return Devuelve por referencia un '1'solo la primera vez.

      */
      void CheckBricks(int &);

      //!\param notBrick Variable que está a '1' si el ladrillo ha sido eliminado.
      int notBrick;

};

#endif // BRICK_H
