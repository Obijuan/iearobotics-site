#ifndef SPACESHIP_H
#define SPACESHIP_H

#include "spaceship.h"
#include "objectgl.h"

class SpaceShip : public ObjectGL
{
public:
	 SpaceShip(int x, int y, vector<ObjectGL*>* world);
	 virtual ~SpaceShip(){}

	 void pressedKey(unsigned char k);
	 void drawGL() const ;

};

#endif // SPACESHIP_H
