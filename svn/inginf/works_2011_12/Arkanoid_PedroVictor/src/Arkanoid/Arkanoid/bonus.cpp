#include "bonus.h"
#include <math.h>
#include <iostream>

#include "SDL/SDL.h"
#include "SDL/SDL_mixer.h"



Bonus::Bonus(int x, int y, int width, int height, vector<ObjectGL *> *world, int tipo):ObjectGL("Bonus",world)

{
    this->x=x;
    this->y=y;
    this->setHeight(height);
    this->setWidth(width);
    this->tipo=tipo;
    vy=0;
    bonusOn=0;
    shootOn=0;

}




void Bonus::drawGL() const {
         glPushMatrix();
         int xi,yi,xf,yf;
         this->getBoundaries(xi,yi,xf,yf);


            if (bonusOn==1)
         {
                if (tipo==1) {glColor3f(1,0,0);}
                if (tipo==2) {glColor3f(0,1,0);}
                if (tipo==3) {glColor3f(0,0,1);}
                glBegin( GL_QUADS );
                glVertex2i(xi,yi);
                glVertex2i(xi,yf);
                glVertex2i(xf,yf);
                glVertex2i(xf,yi);
                glEnd();

                glColor3f(0,1,0);
                if (shoots>0 && shoots<=4){
                   if (shoots>0)
                    {
                       glBegin( GL_QUADS );
                       glVertex2i(100,570);
                       glVertex2i(110,570);
                       glVertex2i(110,590);
                       glVertex2i(100,590);
                       glEnd();

                    }
                   if (shoots>1)
                    {
                       glBegin( GL_QUADS );
                       glVertex2i(115,570);
                       glVertex2i(125,570);
                       glVertex2i(125,590);
                       glVertex2i(115,590);
                       glEnd();
                    }
                   if (shoots>2)
                    {
                       glBegin( GL_QUADS );
                       glVertex2i(130,570);
                       glVertex2i(140,570);
                       glVertex2i(140,590);
                       glVertex2i(130,590);
                       glEnd();
                    }
           }}

         glPopMatrix();

}

void Bonus::simulate(){

         int n=1; //Factor de cambio de velocidad.

         // Temporizador para el bonus 3.
         if (bonustime>=0){bonustime-=1;}
         if (bonustime==0){(*world)[world->size()-2]->setWidth(100);}


         if (bonusOn==1){

         y = y - vy*n;


         for (unsigned int i=0;i<world->size();i++){
                  string name = ((*world)[i])->getName();
                  if ( name == "SpaceShip" ){
                                int col_type;
                                if (collisionWith( (*world)[i] , col_type )){

                                    if (tipo==1){(*world)[3]->gainlife();}
                                    if (tipo==2){shoots=3;}
                                    if (tipo==3){(*world)[world->size()-2]->setWidth(200); bonustime=500;}

                                    eliminar();
                                }

                  }
                  if ( name == "Life" ){
                                int col_type;
                                if (collisionWith( (*world)[i] , col_type ))
                                 {eliminar();}
                  }

                  if ( name == "Brick" ){
                                int col_type;
                                if (collisionWith( (*world)[i] , col_type )){

                               //El bonus transoformado en disparo destruye el ladrillo.

                                    if(tipo==2 && shoots>=0) {
                                    (*world)[i]->eliminar();
                                     eliminar();
                                    (*world)[i+1]->setVB();
                                    }
                                 }
                  }

                   if ( name == "Wall" ){
                                 int col_type;
                                 if (collisionWith( (*world)[i] , col_type ))
                                 {eliminar();}
                  }
         }}
}

void Bonus::eliminar()
{
    setHeight(0);
    setWidth(0);
    setXY(0,0);
    reload=0;
    shootOn=0;

}

// Esta funcion reutiliza el mismo obejto de Bonus como disparo,
// dandole unos nuevos parametros.

void Bonus::disparar(int x)
{
if(shootOn==0){this->x=x;shootOn=1;}

    if(reload==0){

        /*!Reutiliza el mismo Bonus como disparo transformando
            sus dimensiones y carga y ejecuta el efecto del disparo, si quedan disparos.*/
        Mix_Chunk *scratch = NULL;
        y=85;
        setHeight(30);
        setWidth(10);
        vy=-4;        
        if(shoots>0){
          scratch = Mix_LoadWAV( "spaceship_shot.wav" );
          Mix_PlayChannel( -1, scratch, 0 );}
        if (shoots==0){bonusOn=0;}
        shoots-=1;
        reload=1;

    }
}

void Bonus::setVB()
{
    vy=1;
    bonusOn=1;
}
