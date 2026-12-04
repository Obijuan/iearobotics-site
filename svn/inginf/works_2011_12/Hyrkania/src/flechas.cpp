#include "flechas.h"
#include <iostream>
#include <stdio.h>
#include <malloc.h>


/**
 * @brief Constructor de la clase Flechas. Inicializa los parametros de la siguiente forma.
 * @param x: Posición inicial en el eje X
 * @param y: Posicion inicial en el eje Y
 * @param flecha_volando: indica si la flecha esta siendo disparada o no.
 */
Flechas:: Flechas(vector<ObjDibujable*>* mundo): ObjDibujable("Flechas", mundo){

    this->x=0;
    this->y=0;

    this->setHeight(15);  // Dimension de los proyectiles
    this->setWidth(15);


    this->flecha_volando = false;

}


/**
 * @brief Funcion que dibuja las flechas que dispara el heroe,y sus texturas
 */
void Flechas::DibujaGL() const{

    glPushMatrix();

     // Calcula limites de la flecha
     int xi,yi,xf,yf;
     this->getBoundaries(xi,yi,xf,yf);

     if (flecha_volando==true){ // Solo se dibujara si esta volando

          glColor3f(1,1,1); //Color base blanco


    // TEXTURA FLECHA   >>--->

        // Variables textura
        GLuint mitextura;
        int ancho = 40; // dimension en PIXELS de la imagen
        int alto = 40;  // dimension en PIXELS de la imagen
        static unsigned char * data_tex;

        glEnable(GL_TEXTURE_2D); /// Habilita Texturas 2D

        // LEE IMAGEN

                FILE * file;

                        // La imagen depende de hacia donde ha sido disparada

                        if ((f_mira==0)){

                               file = fopen( "flecha0.bmp", "r" );
                        }

                        if ((f_mira==1)){

                                file = fopen( "flecha1.bmp", "r" );
                        }

                        if ((f_mira==2)){

                                file = fopen( "flecha2.bmp", "r" );
                        }

                        if ((f_mira==3)){

                                file = fopen( "flecha3.bmp", "r" );
                        }




                        if (file == NULL ){ /// En caso de error

                            cout<<"No carga textura flecha"<<endl;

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

     glDisable(GL_TEXTURE_2D);  // Deshabilito Textura 2D

     free(data_tex);            // Libera memoria

    }



}


/**
 * @brief Funcion que se encarga de llevar a cabo el disparo de las flechas
          Define la posicion en el espacio y direccion a la que apunta la flecha
 */
void Flechas::disparar(){

    if (flecha_volando==false){

        int xx, yy, mira;
        (*mundo)[10]->getXYMira(xx,yy,mira);  // Uso parametros de posición del Héroe (desde donde dispara)

        this->x=xx;
        this->y=yy;
        this->f_mira=mira;

        this ->flecha_volando=true;
    }


}


/**
 * @brief Funcion que se encarga de simular el vuelo de la flecha.
 *        Cómo se mueve según la dirección y las colisiones con otros objetos del mapa.
 */
void Flechas::simular(){

    int t_x = x;
    int t_y = y;

    if (flecha_volando==true){                  // Solo se mueve si está en el aire (ha sido disparada)

    switch(f_mira){

        case 0:                                 // Traslada flecha en eje Y (ARRIBA)

            y += 5;
            break;

        case 1:                                 // Traslada flecha en eje X (-> DRCH)

            x += 5;
            break;

        case 2:                                 // Traslada flecha en eje Y (ABAJO)

            y -= 5;
            break;

        case 3:                                 // Traslada flecha en eje X (<- IZQ)

             x -= 5;
             break;

        }
    }

    // CHEQUEO COLISIONES DE FLECHA:

       for (unsigned int i=0;i<mundo->size();i++){

               /// Chequeo colisiones con los MUROS
               if ( ((*mundo)[i])->getName() == "Muro" ){
                              if (collisionWith( (*mundo)[i] )){   // Si colisiona la flecha con el muro, es eliminada

                                  eliminar();

                              }
               }
    }

}



/**
 * @brief Funcion que elimina la flecha. Pone la variable flecha_volando a "false" para que no se dibuje.
 */
void Flechas::eliminar(){

    this ->flecha_volando=false;

    this->x=0;
    this->y=0;

}
