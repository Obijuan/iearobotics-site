#ifndef COIN_H
#define COIN_H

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


class Coin: public ObjectGL
{
public:
    // Constructor y Destructor
    Coin(int x, int y,int width, int height, bool cogida, vector<ObjectGL*>* world);
         virtual ~Coin(){}

    void drawGL() const ;
    void GetCoin();
    void simulate();
    void SetCogida(bool cogida);

    //Atributos
    bool cogida;




};

#endif // COIN_H
