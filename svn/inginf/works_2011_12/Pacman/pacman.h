#ifndef PACMAN_H
#define PACMAN_H

#include "objectgl.h"
#include "score.h"
#include "life.h"

#include <string>
#include <GL/glut.h>
#include <iostream>
#include <stdio.h>
#include <malloc.h>
#include <time.h>

class PacMan:public ObjectGL
{
public:
         // Constructor and destructor
         PacMan(int x, int y, vector<ObjectGL*>* world);
         virtual ~PacMan(){}

         // Funciones
         void pressedKey(int k);
         void drawGL() const ;
         void simulate();
         void death();
         void resurrection();

         void SetModeAttack(bool on);
         bool GetModeAttack();


         // Atributos
         bool ModeAttack;
         int direccion_pacman;  // Variable que nos indicará hacia donde mira pacman para poder cargar la textura adecuada (tomará valores de 1 a 4)
                                //El criterio a seguir es el siguiente:
                                // 1-> arriba; 2->derecha; 3->abajo; 4->izquierda
};

#endif // PACMAN_H
