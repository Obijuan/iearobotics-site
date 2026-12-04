#ifndef TEXT_H
#define TEXT_H

#include "objectgl.h"
#include "stdio.h"
#include "string.h"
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

class Text: public ObjectGL
{
public:

    // Constructor y Destructor
    Text(int x, int y, char text, vector<ObjectGL*>* world);
        virtual ~Text(){}
    // Funciones
    void drawGL() const;
    void simulate();

    //Atributos
    char text;


};

#endif // TEXT_H
