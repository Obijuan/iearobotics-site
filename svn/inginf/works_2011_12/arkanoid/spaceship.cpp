#include "spaceship.h"

SpaceShip::SpaceShip(int x, int y, vector<ObjectGL*>* world):ObjectGL("SpaceShip", world)
{
	 this->x=x;
	 this->y=y;
}

void SpaceShip::drawGL() const {
	 glPushMatrix();
	 //Draw SpaceShip
	 int xi,yi,xf,yf;
	 this->getBoundaries(xi,yi,xf,yf);
	 glColor3f(0.1,0.5,0.7);
		 glBegin( GL_QUADS );
		 glVertex2i(xi,yi);
		 glVertex2i(xi,yf);
		 glVertex2i(xf,yf);
		 glVertex2i(xf,yi);
		 glEnd();

	 glPopMatrix(); //End drawing map


}


void SpaceShip::pressedKey(unsigned char c){

	 int former_x = x;
	 int former_y = y;
	 switch(c){
	 case 'a':
		  x-=5;
		  break;
	 case 'd':
		  x+=5;
		  break;
	 }

	 //Check for collisions with walls

	 for (unsigned int i=0;i<world->size();i++){
		  if ( ((*world)[i])->getName() == "Wall" ){
				if (collisionWith( (*world)[i] )){
					 x=former_x;
					 y=former_y;
				}
		  }
	 }
}
