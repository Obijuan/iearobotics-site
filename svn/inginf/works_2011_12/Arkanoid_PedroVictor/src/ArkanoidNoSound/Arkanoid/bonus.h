#ifndef BONUS_H
#define BONUS_H
#include"objectgl.h"

//!Clase Bonus.
class Bonus : public ObjectGL
{
public:


    //!Constructor.
    /*!\param x Coordenada x del centro geométrico del Bonus.
       \param y Coordenada x del centro geométrico del Bonus.
       \param width Anchura del Bonus.
       \param height Altura del Bonus.
       \param *world Vector de punteros ObjectGL donde se guardará.
       \param tipo Tipo de bonus:
       Tipo 1 Bonus vida extra.
       Tipo 2 Bonus disparos.
       Tipo 3 Bonus alarga la nave.

      */

        Bonus(int x, int y, int width, int height, vector<ObjectGL*>* world, int tipo);

        //!\brief Destructor.
        virtual ~Bonus(){}

        //!\brief Dibuja el bonus.
        void drawGL() const;


        //!\brief Elimina el bonus.
        //!Para ello pone a 0 sus coordenadas, dimensiones, reload y shootOn.
        void eliminar();

        //!\brief del bonus.
        void simulate();

        //!\brief Inicia el bonus tipo 2 disparo.
        //!Da velocidad vertical al dsparo vy=1 e indica que esta activo bonusOn=1
        void setVB();

        //!\brief Ejecuta el disparo.
        void disparar(int);

        //!\param bonusOn Indica si el Bonus esta activo.
        int bonusOn;

        //!\param shoots Almacena el número de disparos disponibles.
        int shoots;

        //!\param bonustime Tiempo de duración del Bonus tipo 3 alarga nave.
        int bonustime;

        //!\param reload Variable de control que indica si el disparo sigue en el aire.
        int reload;

        //!\param shootOn Variable que se usa para posicionar el disparo encima de la nave.
        int shootOn;

        //!\param vy Velocidad vertical del disparo.
        double vy;

};

#endif // BONUS_H
