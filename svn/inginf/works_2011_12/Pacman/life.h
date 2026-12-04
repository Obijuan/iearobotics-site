#ifndef LIFE_H
#define LIFE_H

#include "objectgl.h"
#include <iostream>
#include <string>
#include <GL/glut.h>
#include <iostream>
#include <stdio.h>
#include <malloc.h>
#include <time.h>

using namespace std;

class Life: public ObjectGL
{
public:
    // Constructor y Destructor
    Life(int x, int y,int width, int height,int numero_vidas, vector<ObjectGL*>* world);
             virtual ~Life(){}

    // Funciones
    void drawGL() const ;
    void perderLife();

    // Atributos
    int numero_vidas;

};

#endif // LIFE_H
