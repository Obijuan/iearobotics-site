#include "gema.h"
#include <iostream>
#include <stdio.h>
#include <malloc.h>

/**
 * @brief Constructor de la clase Gema. Inicializa los parametros de la siguiente forma.
 * @param x: Posición inicial en el eje X
 * @param y: Posicion inicial en el eje Y
 * @param ancho, alto: indica lo que ocupa en el espacio la gema.
 */
Gema::Gema(int x, int y, vector<ObjDibujable *> *mundo):ObjDibujable("Gema", mundo){

    this-> x = x;
    this-> y = y;

    this ->ancho = 20;
    this ->alto  = 20;

    // Las gemas ocupan un cuadrado de 20x20
    setHeight(ancho);
    setWidth(alto);


}


/**
 * @brief Funcion que dibuja las gemas en el mapa con sus texturas
 */
void Gema::DibujaGL() const{

    glPushMatrix();

    glColor3f(1,1,1); //Blanco de base

  // TEXTURA GEMA  ***************

    // Variables textura
    GLuint mitextura;
    int ancho = 40; /// dimension en PIXELS de la imagen
    int alto = 40;  /// dimension en PIXELS de la imagen
    static unsigned char * data_tex;

    glEnable(GL_TEXTURE_2D); /// Habilita Texturas 2D

    // LEE IMAGEN

                FILE * file;

                        file = fopen( "gema40.bmp", "r" );

                        if (file == NULL ){ /// En caso de error
                            cout<<"No carga textura gema"<<endl;
                        }

                data_tex = (unsigned char *)malloc(ancho*alto*5);
                fread( data_tex, ancho * alto * 5, 1, file );
                fclose( file );

     // CARGA IMAGEN

                glGenTextures(1, &mitextura);
                glBindTexture(GL_TEXTURE_2D,mitextura);

                glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, alto, ancho, 0, GL_BGR_EXT, GL_UNSIGNED_BYTE, data_tex);
                glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
                glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
                glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
                glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);


     // PONE ESA TEXTURA EN EL CUADRADO
              // VERTEX = Tamaño del cuadrado
              // TEXTCOORD = Colocación de la Textura (Desplazado todo 0.5 en eje X para corregir el error de textura desplazada)

             glBegin( GL_QUADS );
                 glTexCoord2d(0.0 + 0.5 ,0.0);   glVertex2i(x   , y);
                 glTexCoord2d(0.0 + 0.5 ,1.0);   glVertex2i(x   , y+20);
                 glTexCoord2d(1.0 + 0.5 ,1.0);   glVertex2i(x+20 , y+20);
                 glTexCoord2d(1.0 + 0.5 ,0.0);   glVertex2i(x+20 , y);
              glEnd();

              glFlush();


     glPopMatrix(); //End drawing map

     glDisable(GL_TEXTURE_2D);  /// Deshabilito Textura 2D

     free(data_tex);            /// Libera memoria


}


/**
 * @brief Funcion que elimina la gema cuando la ha cogido el heroe.
 */
void Gema::eliminar(){

    setHeight(0);
    setWidth(0);
    this->x=-20; // Se va muy lejos :P
    this->y=-20;
  }


