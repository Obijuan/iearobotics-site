#include "spaceship.h"

SpaceShip::SpaceShip(int x, int y, vector<ObjectGL*>* world):ObjectGL("SpaceShip", world)
{
         this->x=x;
         this->y=y;
}

void SpaceShip::drawGL() const {
         glPushMatrix();

         int xi,yi,xf,yf;
         this->getBoundaries(xi,yi,xf,yf);
         glColor3f(1,1,1);
                 glBegin( GL_QUADS );
                 glVertex2i(xi,yi);
                 glVertex2i(xi,yf);
                 glVertex2i(xf,yf);
                 glVertex2i(xf,yi);
                 glEnd();


         glPopMatrix();
}


void SpaceShip::pressedKey(unsigned char c){



         int former_xi = 780 - x_size;
         int former_xd = 20 + x_size;

         switch(c){

         case 'a':
                  x-=12;
                  break;
         case 'd':
                  x+=12;
                  break;

         case 'w':

                  for (unsigned int i=0;i<world->size();i++)
                  {
                      if ((*world)[i]->tipo==2){(*world)[i+1]->disparar(x);}
                  }
                  break;

         }

         //Comprueba las colisiones con los muros.

         for (unsigned int i=0;i<world->size();i++){
                  if ( ((*world)[i])->getName() == "Wall" ){

                                if (collisionWith( (*world)[i])){
                                    //Colisiones por la derecha e izquierda.
                                    if (x<400)
                                       x = former_xd;
                                    if (x>400)
                                        x = former_xi;
                                }
                  }
         }
}
