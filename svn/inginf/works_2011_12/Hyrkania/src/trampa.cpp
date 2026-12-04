#include "trampa.h"
#include <iostream>
#include <stdio.h>
#include <malloc.h>

/**
 * @brief Constructor de la clase Trampa. Inicializa los parametros de la siguiente forma.
 * @param x: Posición inicial en el eje X
 * @param y: Posicion inicial en el eje Y
 * @param tipo: Tipo de trampa (normal, compuerta, compresor)
 * @param turno: Turno para la trampa tipo compresor.
 * @param activa: La trampa comienza activada
 */
Trampa::Trampa(int tipo, int x, int y, vector<ObjDibujable *> *mundo):ObjDibujable("Trampa",mundo)
{
    this->x=x;
    this->y=y;
    this->tipo=tipo;
    this->turno=0;

    this -> activa  = true;

}


/**
 * @brief Funcion que devuelve el estado de la trampa
 * @return activa.
 */
bool Trampa::getEstadoTrampa(){

    return activa;
}

/**
 * @brief Funcion que devuelve el tipo de la trampa
 * @return activa.
 */
int Trampa::getTipoTrampa(){

    return tipo;
}


/**
 * @brief Funcion que dibuja las trampas segun el tipo que sean.
 */
void Trampa::DibujaGL() const {

         glPushMatrix();

        // Calcula limites de la trampa
         int xi,yi,xf,yf;
         this->getBoundaries(xi,yi,xf,yf);


         if(tipo==1 && activa){glColor3f(0,0,0);} // Esta escondida y activa (Negra)
         if(tipo==1 &&!activa){glColor3f(1,1,1);  // Esta desactivada y es de tipo 1 --> Has caído en la trampa!.


             glPushMatrix();

          // TEXTURA TRAMPA TIPO 1 ******************************

                // Variables textura
                GLuint mitextura;
                int ancho = 40; // dimension en PIXELS de la imagen
                int alto = 40;  // dimension en PIXELS de la imagen
                static unsigned char * data_tex;

                glEnable(GL_TEXTURE_2D); // Habilita Texturas 2D

               // LEE IMAGEN

                            FILE * file;

                                    file = fopen( "trampa40.bmp", "r" );

                                    if (file == NULL ){
                                        cout<<"No carga textura trampa"<<endl;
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

                 free(data_tex);            // Libero memoria

              }


        // TRAMPA TIPO 2 (COMPUERTA) ******************************

         if(tipo==2 && activa){glColor3f(0,0,0);} // Esta escondida y activa (Negra)
         if(tipo==2 &&!activa){glColor3f(1,1,1); // Esta desactivada y es de tipo 2 --> blanca.  Compuerta Cerrada!

            glBegin( GL_QUADS );
                 glVertex2i(xi,yi);
                 glVertex2i(xi,yf);
                 glVertex2i(xf,yf);
                 glVertex2i(xf,yi);
                 glEnd();
            glPopMatrix(); //End drawing map

         }

         // TRAMPA TIPO 3 (COMPRESOR) ******************************

          if(tipo==3 && activa){glColor3f(1,1,1); //  Blanca

             glBegin( GL_QUADS );
                  glVertex2i(xi,yi);
                  glVertex2i(xi,yf);
                  glVertex2i(xf,yf);
                  glVertex2i(xf,yi);
                  glEnd();
             glPopMatrix(); //End drawing map

          }



}


/**
 * @brief Funcion que se encarga de simular el movimiento, colisiones y el turno de la trampa si es de tipo compresor (TIPO 3)
 * @brief La simulacion dependera de el temporizador, de si esta o no en el turno correcto
*/
void Trampa::simular(){

    int t_x = this->x;
    int t_y = this->y;

  if(tipo==3){

    // EN CUALQUIER TURNO (cada pulso de nuestro temporizador) ------------------------


     if(turno<25){ // Si no han pasado 25 intervalos de temporizacion, incrementamos variable turno.

             turno++;
        }


    // TURNO DEL COMPRESOR -----------------------------------------------------------------

    if (turno==25){ // Si han pasado 25 intervalos de temporización, la trampa actúa (se mueve)

            turno=0;

          // Funciones para el MOVIMIENTO de la trampa

                y-=10; // Traslada compresor en eje Y (ABAJO)


          // CHEQUEO COLISIONES de la trampa cuando esta en su TURNO

          for (unsigned int i=0;i<mundo->size();i++){

              /// Chequeo colisiones con HEROE
              if ( ((*mundo)[i])->getName() == "Heroe" ){
                     if (collisionWith((*mundo)[i])){

                            (*mundo)[0]-> setVidas(0);  // Si tocas el compresor HAS MUERTO!! :O
                            (*mundo)[10]->eliminar();   // Elimina al heroe (mundo[10])
                     }

              }


        }
    }

  }
}



/**
 * @brief Funcion que desactiva la trampa. Pone la variable activa a "false".
 */
void Trampa::eliminar(){


    this -> activa = false;

    if(tipo==2){
        this->y+=50; // Si la trampa es compuerta, al pisarla se dibuja mas arriba
    }


}
