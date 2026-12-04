#ifndef ENEMY_H
#define ENEMY_H

#include "objectgl.h"
#include "pacman.h"
#include <cstdlib>
#include <ctime>
#include <string>
#include <GL/glut.h>
#include <iostream>
#include <stdio.h>
#include <malloc.h>
#include <time.h>

class Enemy: public ObjectGL
{
public:
         // Constructor y Destructor
         Enemy(int x, int y,int width, int height,int numero, vector<ObjectGL*>* world);
         virtual ~Enemy(){}

         // Funciones
         void drawGL() const ;
         void simulate();
         void death();
         void resurrection();

private:
         // Atributos
         double vx, vy; //velocidad de los malos
         int numero;    //Asignación del numero de fantasma
         int guardar_numero_inicial; // Guardado de la variable anterior, debido a modificaciones en la programacion

         int direccion_fantasma;  // Variable, que al igual que en la clase PacMan,nos indicará la dirección en la que mira
                                  // el fantasma para poder cargar las texturas de forma correcta
                                  //El criterio a seguir es el siguiente:
                                  // 1-> arriba; 2->derecha; 3->abajo; 4->izquierda

};

#endif // ENEMY_H
