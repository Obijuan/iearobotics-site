#ifndef BONUS_H
#define BONUS_H

#include "objectgl.h"
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <string>
#include <GL/glut.h>
#include <iostream>
#include <stdio.h>
#include <malloc.h>
#include <time.h>

using namespace std;


class Bonus: public ObjectGL
{
public:
    // Constructor y Destructor
    Bonus(int x, int y,int width, int height, vector<ObjectGL*>* world);
         virtual ~Bonus(){}

    // Funciones
    void drawGL() const ;
    void GetBonus();
    void simulate();

};

#endif // BONUS_H
