
#include "ball.h"
#include <math.h>
#include <iostream>
#include <time.h>

Ball::Ball(int x, int y, int n, vector<ObjectGL*>* world):ObjectGL("Ball", world)
{
         this->x = x;
         this->y = y;
         this->n = n;
         vx = 0;
         vy = 0;
         radius=10;
         setWidth(2*radius+1);
         setHeight(2*radius+1);
         pos=1;

}

void Ball::simulate(){

         double former_x = x;
         double former_y = y;
         int n=2; //Factor de incremento de la velocidad.

         /*!Se comprueba el estado actual de la bola:

             pos=1 -> La bola permanece encima de la nave.
             pos=0 -> La bola se puede mover libremente.
         */

         if(pos==1)
             {x = (*world)[(world->size()-2)]->Getx();}
         if(pos==0)
             {
             x = x + vx*n;
             y = y + vy*n;}

         //Comprobación de colisiones con los obejtos.

         for (unsigned int i=0;i<world->size();i++){
                  string name = ((*world)[i])->getName();
                  if ( name == "Wall" || name == "SpaceShip" ){
                                int col_type;
                                if (collisionWith( (*world)[i] , col_type )){
                                         switch (col_type){
                                         //Colisiónes por la derecha e izquierda.
                                         case 2:
                                             if (vx<0){
                                             vx=-vx;
                                             x = former_x +vx*n;
                                             break;}
                                         case -2:
                                             if (vx>0){
                                             vx=-vx;
                                             x = former_x +vx*n;
                                             break;}
                                         //Colisiones por arriba y abajo.
                                         case 1:
                                             if(vy<0){
                                             vy=-vy;
                                             y = former_y +vy*n;
                                             break;}
                                         case -1:
                                             if(vy>0){
                                             vy=-vy;
                                             y = former_y +vy*n;
                                             break;}
                                         }
                                }

                  }

                  if (name =="Brick"){
                      int col_type;
                     if (collisionWith( (*world)[i], col_type)){
                         switch (col_type){
                         case 2:
                             if (vx<0){
                                 vx=-vx;
                                 x = former_x +vx*n;
                                 break;}
                         case -2:
                             if (vx>0){
                                 vx=-vx;
                                 x = former_x +vx*n;
                                 break;}
                         case 1:
                             if (vy<0){
                                  vy=-vy;
                                  y = former_y +vy*n;
                                  break;}
                         case -1:
                             if (vy>0){
                                 vy=-vy;
                                 y = former_y +vy*n;
                                 break;}
                         }
                      /*!Después de rebotar con el ladrillo, lo destruye llamando a la
                         funcion eliminar() y en caso de ser un ladrillo al que haya asociado
                         un Bonus lo activa llamando a la función setVB().
                      */

                      (*world)[i]->eliminar();
                      (*world)[i+1]->setVB();
                     }
                  }

                  if (name =="Life"){
                      int col_type;
                     if (collisionWith( (*world)[i], col_type)){
                         (*world)[i]->loselife();
                         reinicio ();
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


void Ball::pressedKey(unsigned char c){

         switch(c){
         case 32:

             if (vx==0 && vy==0){


                 int angle;
                 double initvx;
                 double initvy;

                 do{

                 angle = (rand() % 150 + 30);

                 initvx = (sin(angle)*1);
                 initvy = (cos(angle)*1);

                 }
                 while (angle>80 && angle<110 || initvx==0 || initvy==0);

                 vx=initvx*n;
                 vy=initvy*n;

                 pos=0;
                 break;}
         }

}

void Ball::reinicio()
{
    vx=0; vy=0;
    y=73;
    pos=1;

}
