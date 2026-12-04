#ifndef WALL_H
#define WALL_H

#include "objectgl.h"
#include <cstdlib>
#include <ctime>
#include <string>
#include <GL/glut.h>
#include <iostream>
#include <stdio.h>
#include <malloc.h>
#include <time.h>

class Wall : public ObjectGL
{
public:
         // Constructores y Destructor
         Wall(int x, int y, int width, int height,bool especial, vector<ObjectGL*>* world);
         Wall(int x, int y, bool color,float R, float G, float B, int width, int height, vector<ObjectGL*>* world);
         virtual ~Wall(){};

         //Funciones
         void drawGL() const;

         // Atributos
         float R,G,B;
         bool color;

};

#endif // WALL_H
