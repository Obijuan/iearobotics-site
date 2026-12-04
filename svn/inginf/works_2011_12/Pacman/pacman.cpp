#include "pacman.h"
#include <iostream>
#include <malloc.h>

using namespace std;

PacMan::PacMan(int x, int y, vector<ObjectGL*>* world):ObjectGL("PacMan", world)
{
         this->x=x;
         this->y=y;
         direccion_pacman=2;
         ModeAttack=false;
}

void PacMan::drawGL() const {
         glPushMatrix();
         //Draw PacMan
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

                         switch(direccion_pacman)
                         {

                                case 1:

                                 file = fopen( "PACMAN1.bmp", "r" );  //MI ARCHIVO
                                 break;

                                case 2:

                                  file = fopen( "PACMAN2.bmp", "r" );
                                  break;

                                case 3:

                                  file = fopen( "PACMAN3.bmp", "r" );
                                  break;

                                case 4:

                                  file = fopen( "PACMAN4.bmp", "r" );
                                  break;

                         }

                                 if (file == NULL )
                                 {
                                     cout<<"No carga textura de pacman"<<endl;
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

              free(data_tex); // libero el espacio asignado a data_tex

              glDisable(GL_TEXTURE_2D);  //Desabilito Textura 2D


}


void PacMan::pressedKey(int c){

         int former_x = x;
         int former_y = y;

         switch(c){
         case GLUT_KEY_LEFT:
                  x-=10;
                  direccion_pacman=4;
                  break;
         case GLUT_KEY_RIGHT:
                  x+=10;
                  direccion_pacman=2;
                  break;
         case GLUT_KEY_UP:
                  y+=10;
                  direccion_pacman=1;
                  break;
         case GLUT_KEY_DOWN:
                  y-=10;
                  direccion_pacman=3;
                  break;

         }

         for (unsigned int i=0;i<world->size();i++)
         {
                  if ( ((*world)[i])->getName() == "Wall" )
                  {
                                if (collisionWith( (*world)[i] ))
                                {
                                         x=former_x;
                                         y=former_y;
                                }
                  }
          }
}

void PacMan::simulate()
{

         //Check for collisions with enemies

        for (unsigned int i=0;i<world->size();i++)
        {
            if (((*world)[i])-> getName() == "Enemy")
            {
                if (collisionWith((*world)[i]) )
                {
                      // Colisión con los enemigos en función del modo de Pacman
                      /**********************************************************************/
                      if(ModeAttack==false) // MODO HUIR
                      {
                          /* llamamos a la función death para que pacman desaparezca del mapa */
                          death();
                          /* Llamamos a la función perderLife de la clase Life (que ocupa la ultima posicion del vector mundo) */
                          ((*world)[1])->perderLife();
                          /* Ahora con resurrection Pacman resucita en el punto de inicio */
                          resurrection();
                      }
                      /**********************************************************************/
                      if(ModeAttack==true) // MODO ATAQUE
                      {
                          /* llamamos a la función que suma puntos cada vez que pacman se coma al fantasma */
                            ((*world)[0])->GhostPoints();

                          /* llamamos a la función death() de la clase enemy */
                            ((*world)[i])->death();

                          /* Llamamos a la funcion que recoloca a los fantasmas en su posicion inicial*/
                            ((*world)[i])->resurrection();

                      }
                      /**********************************************************************/
                }
            }



        } // end for
}

void PacMan::death()
{
    setWidth(0);
    setHeight(0);
    setXY(0,0);
}
void PacMan::resurrection()
{
    setWidth(40);
    setHeight(40);
    setXY(400,50);

}

// Función que inicializa el modo de ataque de pacman.
void PacMan::SetModeAttack(bool on)
{
    ModeAttack=on;
}

bool PacMan::GetModeAttack()
{
    return ModeAttack;
}
