#include "life.h"

Life::Life(int lifes, int x, int y, int width, int height, vector<ObjectGL *> *world):ObjectGL("Life",world)
{
    this->x=x;
    this->y=y;
    this->setHeight(height);
    this->setWidth(width);
    this->lifes=lifes;

}

void Life::CheckLife(int & n)
{n=lifes;}

//Pared inferior
void Life ::drawGL() const
{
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

             glColor3f(1,0,0);
             if (lifes>0 && lifes<=4){
                if (lifes>0)
                 {
                    glBegin( GL_QUADS );
                    glVertex2i(700,570);
                    glVertex2i(710,570);
                    glVertex2i(710,590);
                    glVertex2i(700,590);
                    glEnd();

                 }
                if (lifes>1)
                 {
                    glBegin( GL_QUADS );
                    glVertex2i(715,570);
                    glVertex2i(725,570);
                    glVertex2i(725,590);
                    glVertex2i(715,590);
                    glEnd();
                 }
                if (lifes>2)
                 {
                    glBegin( GL_QUADS );
                    glVertex2i(730,570);
                    glVertex2i(740,570);
                    glVertex2i(740,590);
                    glVertex2i(730,590);
                    glEnd();
                 }
                if (lifes>3)
                 {
                    glBegin( GL_QUADS );
                    glVertex2i(745,570);
                    glVertex2i(755,570);
                    glVertex2i(755,590);
                    glVertex2i(745,590);
                    glEnd();
                 }
               }

             glPopMatrix();
}
