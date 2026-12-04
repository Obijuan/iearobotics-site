#include "enemy.h"
#include <malloc.h>

Enemy::Enemy(int x, int y,int width, int height,int numero, vector<ObjectGL*>* world):ObjectGL("Enemy", world)
{
         this->x=x;
         this->y=y;
         this->setHeight(height);
         this->setWidth(width);
         this->numero=numero;
         guardar_numero_inicial=numero; // Guardamos el "nombre" de cada fantasma, para poder identificarlo

}

void Enemy::drawGL() const {
         glPushMatrix();
         //Draw Phantom or Ghost pacman
         int xi,yi,xf,yf;
         this->getBoundaries(xi,yi,xf,yf);

         //VARIABLES TEXTURA
                 GLuint texturaguay; //texture
                 int ancho = 40; // imagen en disco PIXELS
                 int alto = 40;  // imagen en disco PIXELS
                 static unsigned char * data_tex;

                 glEnable(GL_TEXTURE_2D); //Habilita Texturas 2D

                 // Leemos la imagen

                         FILE * file;

                         if (((*world)[2])->GetModeAttack()== true)  // Si PacMan está en modo ataque debido a algun bonus
                                                                                   //Los fantasmas cambiarán su imagen habitual
                         {
                             file = fopen( "FantasmistaDeath.bmp", "r" );  // El archivo imagen

                         }
                         if (((*world)[2])->GetModeAttack()== false) // Cambio el else por un if específico
                         {
                                 switch(direccion_fantasma)
                                 {
                                    case 1:

                                         file = fopen( "Fantasma1.bmp", "r" );  // El archivo imagen
                                         break;
                                    case 2:

                                          file = fopen( "Fantasma2.bmp", "r" );
                                          break;
                                    case 3:

                                          file = fopen( "Fantasma3.bmp", "r" );
                                          break;
                                    case 4:

                                          file = fopen( "Fantasma4.bmp", "r" );
                                          break;
                                  }
                        }



                                 if (file == NULL )
                                 {
                                     cout<<"No carga textura de los fantasmitas"<<endl;
                                 }

                         data_tex = (unsigned char *)malloc(ancho*alto*5);
                         fread( data_tex, ancho * alto * 5, 1, file );
                         fclose( file );

                 // Cargamos la imagen de la textura

                         glGenTextures(1, &texturaguay);
                         glBindTexture(GL_TEXTURE_2D,texturaguay);

                         glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, alto, ancho, 0, GL_BGR_EXT, GL_UNSIGNED_BYTE, data_tex);
                         glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
                         glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
                         glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
                         glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);


                      glBegin( GL_QUADS );
                          glTexCoord2d(0.0 +0.4,0.0);   glVertex2i(xi,yi);
                          glTexCoord2d(0.0 +0.4, 1.0);   glVertex2i(xi,yf);
                          glTexCoord2d(1.0 +0.4, 1.0);   glVertex2i(xf,yf);
                          glTexCoord2d(1.0 +0.4, 0.0);   glVertex2i(xf,yi);
                       glEnd();




                       glFlush();


              glPopMatrix(); //End drawing map

              delete(data_tex); // Libera el espacio reservado para data_tex

              glDisable(GL_TEXTURE_2D);  //Desabilito Textura 2D

         glPopMatrix(); //End drawing map


}

void Enemy::simulate()
{

    int x_inicial=x;
    int y_inicial=y;

    int random_integer = (rand()%4) + guardar_numero_inicial;    // genera numeros aleatorios para determinar que dirección tomarán los muñecos (solo 4 casos)


    //MISION 1: SALIR DE LA CARCEL DONDE SE ALBERGAN


    switch (numero){


            case 1: //Segundo fantasmita. Colocado en el centro de la "carcel"

                if(y!=400)
                {
                    especial=true;
                    vx=0;
                    vy=2;
                    x = x + vx*1;
                    y = y + vy*1;
                    direccion_fantasma= 1;
                }

                if (y==400)
                {
                    especial=false;
                    numero=0;

                }

                break;



           case 2:     //Tercer fantasmita. Colocado en el centro derecha de la carcel


               if(x!=400)
               {
                   vx=-1;
                   vy=0;
                   x = x + vx*1;
                   y = y + vy*1;

                   direccion_fantasma=4;

               }

               if (x==400)
               {
                   numero=1;
               }

               break;

            case 3:     //Cuarto fantasmita. Colocado en el centro derecha de la carcel


                if(x!=400)
                {
                        vx=1;
                        vy=0;
                        x = x + vx*1;
                        y = y + vy*1;
                        direccion_fantasma=2;

                }

                if (x==400)
                {
                    numero=1;
                }

                break;





            // MISION 2: UNA VEZ FUERA MOVERSE LIBREMENTE


           case 0:     // Primer fantasmita. Comienza fuera de la carcel

                    especial=false;
                    switch (random_integer)
                    {
                        case 0:
                        case 5:

                           especial=false;
                           vx=-3;        // El fantasmita irá hacia la izquierda
                           vy=0;
                           x = x + vx*1;
                           y = y + vy*1;

                           direccion_fantasma=4;
                           break;

                        case 1:
                        case 6:

                        especial=false;
                           vx=3;         // El fantasmita irá hacia la derecha
                           vy=0;
                           x = x + vx*1;
                           y = y + vy*1;

                           direccion_fantasma=2;
                           break;

                        case 2:
                        case 4:

                        especial=false;
                           vx=0;          // El fantasmita irá hacia abajo
                           vy=-3;
                           x = x + vx*1;
                           y = y + vy*1;

                           direccion_fantasma=3;
                           break;

                        case 3:

                        especial=false;
                           vx=0;          // El fantasmita irá hacia arriba
                           vy=3;
                           x = x + vx*1;
                           y = y + vy*1;

                           direccion_fantasma=1;
                           break;

                    }

                    srand((unsigned)time(0));   // Tiempo de espera para no realizar el random demasiado rápido

                    break;
   }

        for (unsigned int i=0;i<world->size();i++)
        {

                          if ( ((*world)[i])->getName() == "Wall")
                          {
                                        int colision_type;
                                        if (collisionWith( (*world)[i] , colision_type ))
                                        {
                                                switch (colision_type)
                                                 {
                                                     //right left collision
                                                     case 2:
                                                         if (vx<0)
                                                         {

                                                             x=x_inicial;
                                                             y=y_inicial;
                                                             break;
                                                         }
                                                     case -2:
                                                         if (vx>0)
                                                         {
                                                              x= x_inicial;
                                                              y=y_inicial;
                                                              break;
                                                         }

                                                     //top bottom collision
                                                     case 1:
                                                         if(vy<0)
                                                         {
                                                              x= x_inicial;
                                                              y=y_inicial;

                                                             break;
                                                         }

                                                     case -1:
                                                         if(especial==false)
                                                         {

                                                              x= x_inicial;
                                                              y=y_inicial;


                                                         }
                                                         if (especial==true)
                                                         {
                                                             vx=0;          // El fantasmita seguirá hacia arriba, ignorando el muro rojo
                                                             vy=1;
                                                             x = x + vx*1;
                                                             y = y + vy*1;
                                                         }
                                                         break;
                                                 }


                                        }

                            }



         }
}




void Enemy::death()
{
   setWidth(0);
   setHeight(0);
   setXY(0,0);
   numero=guardar_numero_inicial;
   especial=true;

}

void Enemy::resurrection()
{

    setWidth(40);
    setHeight(40);

    switch (numero){

        case 0:
            setXY(400,200);  // El fantasma cero reaparece fuera de la carcel para añadir dificultad al juego
            break;
        case 1:
            setXY(400,300);
            break;

        case 2:
            setXY(450,300);
            break;

        case 3:
            setXY(350,300);
            break;


    }
}
