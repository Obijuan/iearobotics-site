#include "wall.h"

Wall::Wall(int x, int y, int width, int height, vector<ObjectGL *> *world):ObjectGL("Wall",world)
{
         this->x=x;
         this->y=y;
         this->setHeight(height);
         this->setWidth(width);
}

void Wall::drawGL() const {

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

