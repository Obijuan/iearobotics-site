#include "life.h"
#include "malloc.h"

Life::Life(int x, int y,int width, int height,int numero_vidas, vector<ObjectGL*>* world) :ObjectGL("Life", world)
{
    this->x=x;
    this->y=y;
    this->setHeight(height);
    this->setWidth(width);
    this->numero_vidas=numero_vidas;
}

void Life:: drawGL() const{

    glPushMatrix();
    //Draw Lifes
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

                            file = fopen( "PACMAN2.bmp", "r" );  //MI ARCHIVO

                            if (file == NULL )
                            {
                                cout<<"No carga textura de marcador de vidas"<<endl;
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

                  if (numero_vidas>0)
                   {
                        glBegin( GL_QUADS );
                        glTexCoord2d(0.0 +0.4,0.0);        glVertex2i(xi,yi);
                        glTexCoord2d(0.0 +0.4 ,1.0);   glVertex2i(xi,yf);  //desajuste???
                        glTexCoord2d(1.0  +0.4,1.0);   glVertex2i(xf,yf);
                        glTexCoord2d(1.0 +0.4 ,0.0);        glVertex2i(xf,yi);
                        glEnd();

                   }

                  if (numero_vidas>1)
                  {
                       glBegin( GL_QUADS );
                       glTexCoord2d(0.0 +0.4,0.0);    glVertex2i(xi,yi+60);
                       glTexCoord2d(0.0 +0.4 ,1.0);    glVertex2i(xi,yf+60);
                       glTexCoord2d(1.0 +0.4 ,1.0);    glVertex2i(xf,yf+60);
                       glTexCoord2d(1.0 +0.4 ,0.0);    glVertex2i(xf,yi+60);
                       glEnd();

                  }

                  if (numero_vidas>2)
                   {
                        glBegin( GL_QUADS );
                        glTexCoord2d(0.0 +0.4 ,0.0);   glVertex2i(xi,yi+120);
                        glTexCoord2d(0.0 +0.4 ,1.0);   glVertex2i(xi,yf+120);
                        glTexCoord2d(1.0 +0.4 ,1.0);   glVertex2i(xf,yf+120);
                        glTexCoord2d(1.0 +0.4  ,0.0);   glVertex2i(xf,yi+120);
                        glEnd();

                   }

                  glFlush();


         glPopMatrix(); //End drawing map

         free(data_tex); // libero el espacio asignado a data_tex

         glDisable(GL_TEXTURE_2D);  //Desabilito Textura 2D

     ///////////////////////////////////////////////////////////////////////////////////////


}

void Life:: perderLife()
{
    /* Esta función es llamada desde la clase Pacman cuando es comido por un fantasma */
    numero_vidas-=1;

    if (numero_vidas==0)
    {
        cout<< "Game Over"<<endl;
        ((*world)[0])->FicherosSalida();
        exit(0);

    }

}
