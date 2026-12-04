#include "hechizo.h"
#include <iostream>
#include <stdio.h>
#include <malloc.h>

/**
 * @brief Constructor de la clase Hechizo. Inicializa los parametros de la siguiente forma.
 * @param x: Posición inicial en el eje X
 * @param y: Posicion inicial en el eje Y
 * @param hechizo_volando: indica si el hechizo esta en el aire.
 * @param hechizo_mira: indica la direccion hacia la que se dirige siempre ese objeto hechizo.
 */
Hechizo:: Hechizo(int hechizo_mira, vector<ObjDibujable*>* mundo): ObjDibujable("Hechizo", mundo){

    this->x=0;
    this->y=0;

    this->setHeight(10);  // Dimension de los proyectiles
    this->setWidth(10);

    this->hechizo_mira=hechizo_mira;

    this->hechizo_volando = false;

}

/**
 * @brief Funcion que dibuja los hechizos en el mapa con sus texturas
 */
void Hechizo::DibujaGL() const{

    // Calcula limites del hechizo
    int xi,yi,xf,yf;
    this->getBoundaries(xi,yi,xf,yf);

    if (hechizo_volando==true){

        glPushMatrix();

        glColor3f(1,1,1); //Color base blanco


        // TEXTURA HECHIZO   >>--->

            /// Variables textura
            GLuint mitextura;
            int ancho = 40; // dimension en PIXELS de la imagen
            int alto = 40;  // dimension en PIXELS de la imagen
            static unsigned char * data_tex;

            glEnable(GL_TEXTURE_2D); // Habilita Texturas 2D

        // LEE IMAGEN

            FILE * file;

                file = fopen( "bolafuego.bmp", "r" );

                 if (file == NULL ){ // En caso de error
                     cout<<"No carga textura heroe"<<endl;
                 }

                data_tex = (unsigned char *)malloc(ancho*alto*3);
                fread( data_tex, ancho * alto * 3, 1, file );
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
              // TEXTCOORD = Colocación de la Textura (Desplazado todo 0.45 en eje X para corregir el error de textura desplazada)

                 glBegin( GL_QUADS );
                        glTexCoord2d(0.0 + 0.45 ,0.0);   glVertex2i(xi,yi);
                        glTexCoord2d(0.0 + 0.45 ,1.0);   glVertex2i(xi,yf);
                        glTexCoord2d(1.0 + 0.45 ,1.0);   glVertex2i(xf,yf);
                        glTexCoord2d(1.0 + 0.45 ,0.0);   glVertex2i(xf,yi);
                 glEnd();

                 glFlush();

            glPopMatrix(); //End drawing map

            glDisable(GL_TEXTURE_2D);  /// Deshabilito Textura 2D

            free(data_tex);            /// Libero memoria
    }
}


/**
 * @brief Funcion que se encarga de llevar a cabo el disparo de los hechizos
 */
void Hechizo::disparar(){

    if (hechizo_volando==false){

        int xx, yy, mira;
        (*mundo)[12]->getXYMira(xx,yy,mira);  // Uso parametros de posición del Malo (desde donde dispara)

        this->x=xx;
        this->y=yy;


        this ->hechizo_volando=true;
    }


}


/**
 * @brief Funcion que se encarga de simular el vuelo del hechizo.
 *       Cómo se mueve según la dirección y las colisiones con otros objetos del mapa.
 */
void Hechizo::simular(){

    int t_x = x;
    int t_y = y;

    if (hechizo_volando==true){  // Solo se mueve si esta en el aire

     switch(hechizo_mira){

        case 0:                 // traslada flecha en eje Y (ARRIBA)
            y += 2;
            break;

        case 1:                 // Traslada flecha en eje X (-> DRCH)
            x += 2;
            break;

        case 2:                 // Traslada flecha en eje Y (ABAJO)
            y -= 2;
            break;

        case 3:                 // Traslada flecha en eje X (<- IZQ)
             x -= 2;
             break;

      }
    }

    // CHEQUEO COLISIONES DE HECHIZO:

       for (unsigned int i=0;i<mundo->size();i++){


               // Chequeo colisiones con los MUROS de la mazmorra
               if ( ((*mundo)[i])->getName() == "Muro" ){
                              if (collisionWith( (*mundo)[i] )){  // Si colision con muro, es eliminado

                                       eliminar();

                              }
               }
    }

}


/**
 * @brief Funcion que elimina el hechizo cuando este ha colisionado con algo.  Pone la variable hechizo_volando a "false" para que no se dibuje.
 */
void Hechizo::eliminar(){

    this ->hechizo_volando=false;

    this->x=0;
    this->y=0;

}
