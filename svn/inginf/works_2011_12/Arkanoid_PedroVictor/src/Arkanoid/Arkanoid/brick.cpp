#include "brick.h"

Brick::Brick(int x, int y, int width, int height, vector<ObjectGL *> *world, int tipo):ObjectGL("Brick",world)

{
    this->x=x;
    this->y=y;
    this->setHeight(height);
    this->setWidth(width);
    this->tipo=tipo;
    notBrick=0;
}

void Brick::CheckBricks(int & n)
{
    if(notBrick==1)
       { n-=1;
        notBrick=0;}

}


void Brick::drawGL() const {

         glPushMatrix();

         int xi,yi,xf,yf;
         this->getBoundaries(xi,yi,xf,yf);

                glColor3f(0,0,0);
                glBegin( GL_QUADS );
                glVertex2i(xi,yi);
                glVertex2i(xi,yf);
                glVertex2i(xf,yf);
                glVertex2i(xf,yi);
                glEnd();

         if (tipo==0) {glColor3f(1,0.5,0);}
         if (tipo==1) {glColor3f(1,0,0);}
         if (tipo==2) {glColor3f(0,1,0);}
         if (tipo==3) {glColor3f(0,0,1);}
         if (tipo==4) {glColor3f(1,1,0);}

                 glBegin( GL_QUADS );
                 glVertex2i(xi+1,yi);
                 glVertex2i(xi+1,yf);
                 glVertex2i(xf-1,yf);
                 glVertex2i(xf-1,yi);
                 glEnd();

                 glColor3f(0,0,0);

                 glBegin( GL_QUADS );
                 glVertex2i(xi+5,yi+5);
                 glVertex2i(xi+5,yf-5);
                 glVertex2i(xf-5,yf-5);
                 glVertex2i(xf-5,yi+5);

                 glEnd();



         glPopMatrix(); //End drawing map


}

void Brick::eliminar()
{
    setHeight(0);
    setWidth(0);
    setXY(0,0);
    notBrick=1;

}
