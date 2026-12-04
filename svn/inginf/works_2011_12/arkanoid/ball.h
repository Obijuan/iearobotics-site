#ifndef BALL_H
#define BALL_H

#include "objectgl.h"

class Ball : public ObjectGL
{
public:
	 Ball(int x, int y, double vx, double vy, vector<ObjectGL*>* world);
	 virtual ~Ball(){}
	 void drawGL() const ;

	 void simulate();

private:
	 double vx, vy; //the speed
	 double radius;
};

#endif // BALL_H
