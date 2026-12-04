#ifndef LIFE_H
#define LIFE_H

#include "objectgl.h"

//!Clase Vida.
class Life : public ObjectGL
{
public:

    //!Constructor.
    /*!\param x Coordenada x del centro geométrico de la barra penalizadora.
       \param y Coordenada x del centro geométrico de la barra penalizadora.
       \param width Anchura de la barra.
       \param height Altura de la barra.
       \param *world Vector de punteros ObjectGL donde se guardará.
    */
        Life(int, int, int, int, int, vector<ObjectGL*>* world);

        //!\brief Destructor.
        ~Life(){}

        //!\brief Dibuja el contador de vidas y la barra penalizadora.
        void drawGL() const;

        //!\brief Suma una vida.
        void gainlife(){lifes+=1;}

        //!\brief Resta una vida.
        void loselife(){lifes-=1;}

        /*!\brief Comprueba el número de vidas restantes.
           \return Devuelve por parámetro el número de vidas.
        */
        void CheckLife(int &);

        //!\param lifes Guarda el número de vidas.
        int lifes;

};

#endif // LIFE_H
