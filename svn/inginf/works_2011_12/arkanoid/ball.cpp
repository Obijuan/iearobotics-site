#include "ball.h"
#include <math.h>
#include <iostream>

Ball::Ball(int x, int y, double vx, double vy, vector<ObjectGL*>* world):ObjectGL("Ball", world)
{
	 this->x = x;
	 this->y = y;
	 this->vx = vx;
	 this->vy = vy;
	 radius=10;
	 setWidth(2*radius);
	 setHeight(2*radius);
}

void Ball::simulate(){
	 double former_x = x;
	 double former_y = y;
	 x = x + vx*1;
	 y = y + vy*1;

	 //Check for collisions with walls or spaceship

	 for (unsigned int i=0;i<world->size();i++){
		  string name = ((*world)[i])->getName();
		  if ( name == "Wall" || name == "SpaceShip" ){
				int col_type;
				if (collisionWith( (*world)[i] , col_type )){
					 switch (col_type){
					 //right left collision
					 case 2:
					 case -2:
						  vx=-vx;
						  x = former_x +vx*1;
						  break;
					 //top bottom collision
					 case 1:
					 case -1:
						  vy=-vy;
						  y = former_y +vy*1;
						  break;
					 }
				}
		  }
	 }
}


void Ball::drawGL() const {

	 float angle;
	 glPushMatrix();
	 glColor3f(0.0f, 1.0f, 0.0f);
	 glBegin(GL_POLYGON);
	 for(unsigned int i = 0; i < 360; i+=5) {
		  angle = M_PI*i/180;
		  int xp = x + radius*cos(angle);
		  int yp = y + radius*sin(angle);
		  glVertex2i(xp, yp);
	 }
	 glEnd();
	 glPopMatrix();
}




