#include "wall.h"


Wall::Wall(int x, int y, int width, int height, bool especial,vector<ObjectGL *> *world):ObjectGL("Wall",world)
{
         this->x=x;
         this->y=y;
         this->setHeight(height);
         this->setWidth(width);
         this->especial=especial;
         color=false;

}
Wall::Wall(int x, int y, bool color,float R, float G, float B, int width, int height, vector<ObjectGL*>* world):ObjectGL("Wall",world)
{
    this->x=x;
    this->y=y;
    this->R=R;
    this->G=G;
    this->B=B;
    this->setHeight(height);
    this->setWidth(width);
    this->color=color;
    especial=false;
}


void Wall::drawGL() const {
         glPushMatrix();
         //Draw Walls
         int xi,yi,xf,yf;
         this->getBoundaries(xi,yi,xf,yf);
         //COLORS
         if (especial == true)
            {glColor3f(0.9,0.2,0.2);}
         if (color==true)
            {glColor3f(R,G,B);}
         else
            {glColor3f(0.9,0.9,0.1);}

                 glBegin( GL_QUADS );
                 glVertex2i(xi,yi);
                 glVertex2i(xi,yf);
                 glVertex2i(xf,yf);
                 glVertex2i(xf,yi);
                 glEnd();

         glPopMatrix(); //End drawing map
}

