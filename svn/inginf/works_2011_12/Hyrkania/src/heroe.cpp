#include "heroe.h"
#include <string>
#include <GL/glut.h>
#include <iostream>
#include <stdio.h>
#include <malloc.h>

/**
 * @brief Constructor de la clase Heroe. Inicializa los parametros de la siguiente forma.
 * @param x, y: Coordenadas iniciales del heroe
 * @param h_mira: Inicialmente el heroe mira para abajo.
 * @param estas_vivo: Inicialmente el heroe esta vivo... pero no por mucho tiempo!
 */
Heroe::Heroe(int x, int y, vector<ObjDibujable*>* mundo):ObjDibujable("Heroe", mundo) {

    this->x=x;
    this->y=y;

    this->estas_vivo = true;
    this->h_mira=2;             //Mira para abajo
}


/**
 * @brief Funcion que dibuja al heroe en el mapa con sus texturas
 */
void Heroe::DibujaGL () const {


    glPushMatrix();

    // Calcula limites del heroe
     int xi,yi,xf,yf;
     this->getBoundaries(xi,yi,xf,yf);

     if (estas_vivo){ glColor3f(1,1,1);}  // Estas vivo (blanco de fondo)
     if (!estas_vivo){ glColor3f(1,0,0);} // Estas muerto! (rojo)


 // TEXTURAS HEROE

     // Variables textura
     GLuint mitextura;
     int ancho = 40; // dimension en PIXELS de la imagen
     int alto = 40;  // dimension en PIXELS de la imagen
     static unsigned char * data_tex;

     glEnable(GL_TEXTURE_2D); // Habilita Texturas 2D

     // LEE IMAGEN

                FILE * file;

                        // La imagen depende de hacia donde mira el heroe

                        if ((h_mira==0)){

                                file = fopen( "arquero0_40.bmp", "r" );
                        }

                        if ((h_mira==1)|(h_mira==2)){

                                file = fopen( "arquero1_40.bmp", "r" );
                        }

                        if ((h_mira==3)){

                                file = fopen( "arquero3_40.bmp", "r" );
                        }


                        if (file == NULL ){ /// En caso de error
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

     glDisable(GL_TEXTURE_2D);  // Deshabilito Textura 2D

     free(data_tex);            // Libero memoria

}


/**
 * @brief Funcion que obtiene las coordenadas del heroe y hacia donde mira
 * @return x, y, h_mira.
 */
void Heroe:: getXYMira(int &x, int &y,int &mira){

    x=this->x;
    y=this->y;
    mira=this->h_mira;

}

/**
 * @brief Funcion que obtiene el estado del heroe.
 * @return estas_vivo.
 */
bool Heroe::getEstadoHeroe(){

    return estas_vivo;
}


/**
 * @brief Funcion que mueve al heroe o dispara flecha si se pulsa los controles del teclado
 */
void Heroe::pressedKey(unsigned char c){

    int t_x = x;
    int t_y = y;

    if (estas_vivo==true){  // Solo te mueves si estas vivo

    switch(c){

        case 'a':
                x-=10;      // Traslada heroe en eje X (<- IZQ)
                h_mira=3;
                break;
        case 'd':
                x+=10;      // Traslada heroe en eje X (-> DCHA)
                h_mira=1;
                break;

        case  'w':
                y+=10;      // Traslada heroe en eje Y (ARRIBA)
                h_mira=0;
                break;

        case  's':
                y-=10;      // Traslada heroe en eje Y (ABAJO)
                h_mira=2;
                break;


       case 'p':            // Disparar FLECHA   >>--->

         for (unsigned int i=0;i<mundo->size();i++){

              if ( ((*mundo)[i])->getName() == "Flechas" ){

                    (*mundo)[i]->disparar(); //El Objeto FLECHAS está en el vector mundo[i]
              }
         }
     }

    }

    // CHEQUEO COLISIONES DE HEROE:

    for (unsigned int i=0;i<mundo->size();i++){


            // Chequeo colisiones con los MUROS de la mazmorra
            if ( ((*mundo)[i])->getName() == "Muro" ){
                           if (collisionWith( (*mundo)[i] )){  // Si colisionas, no te mueves
                                    x=t_x;
                                    y=t_y;
                           }
            }

           // Chequeo colisiones con puntos de VIDA
            if ( ((*mundo)[i])->getName() == "Vidas" ){
                          if (collisionWith( (*mundo)[i])){

                                    (*mundo)[0]->ganovida();  // Aplico ganar una vida en los ATRIBUTOS (mundo [0])
                                    (*mundo)[i]->eliminar();  // Elimino ese punto de vida
                      }
            }

            // Chequeo colisiones GEMAS
             if ( ((*mundo)[i])->getName() == "Gema" ){
                           if (collisionWith( (*mundo)[i])){

                                     (*mundo)[0]->ganogema();  // Aplico ganar una gema en los ATRIBUTOS (mundo [0])
                                     (*mundo)[i]->eliminar();  // Elimino esa gema del mapa
                       }
             }


            // Chequeo colisiones con HECHIZOS del Malo
             if ( ((*mundo)[i])->getName() == "Hechizo" ){
                           if (collisionWith( (*mundo)[i])){

                                     (*mundo)[0]->pierdovida();  // Aplico perder una vida en los ATRIBUTOS (mundo [0])
                                     (*mundo)[i]->eliminar();   // Elimino ese hechizo
                       }
             }


            // Chequeo colisiones con TRAMPA
             if ( ((*mundo)[i])->getName() == "Trampa" ){
                           if (collisionWith( (*mundo)[i])){  // IT'S A TRAP!!!

                              // Si es de TIPO 1 la TRAMPA, te daña y se desactiva
                               if ((*mundo)[i]->getTipoTrampa()==1){

                                    if ((*mundo)[i]->getEstadoTrampa()){ // Si está activa cuando la pisas

                                        (*mundo)[0]->pierdovida();       // Aplico perder una vida en los ATRIBUTOS (mundo [0])
                                        (*mundo)[i]->eliminar();         // Elimino esa Trampa (se desactiva y se muestran los pinchos)
                                    }

                                    // Comprobacion de si heroe sigue con vida
                                    if ( (*mundo)[0]->getVidas() <= 0){  // Mira en Atributos cuantas vidas te quedan

                                        (*mundo)[10]->eliminar(); ;      // HAS MUERTO!! :O  Elimina al heroe (mundo [10])
                                    }

                                }

                               // Si es de TIPO 2 la trampa, se desactiva y cierra la compuerta (es como un muro)
                                 if ((*mundo)[i]->getTipoTrampa()==2){

                                     if ((*mundo)[i]->getEstadoTrampa()){ // Si está activa cuando la pisas

                                         (*mundo)[i]->eliminar();         // Elimino esa Trampa (se vuelve blanca y desactivada)
                                     }

                                     else{                                // Si está desactivada cuando la pisas, actúa como un muro
                                            x=t_x;
                                            y=t_y;
                                     }
                                  }

                                 // Si es de TIPO 3 la trampa, y la tocas, el heroe muere!
                                   if ((*mundo)[i]->getTipoTrampa()==3){

                                       (*mundo)[0]-> setVidas(0);  // Si tocas el compresor HAS MUERTO!! :O
                                       (*mundo)[10]->eliminar();   // Elimina al heroe (mundo[10])

                                    }


                           }
             }
    }  

}


/**
 * @brief Funcion que elimina al heroe cuando ha muerto. Pone la variable estas_vivo a "false".
 */
void Heroe::eliminar()
{
  this -> estas_vivo = false;
}


