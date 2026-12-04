#include "atributos.h"
#include <iostream>
#include <stdio.h>
#include <malloc.h>
#include <string.h>


/**
 * @brief Constructor de la clase Atributos. Inicializa los parametros de la siguiente forma.
 * @param vidas: numero de vidas iniciales
 * @param gemas: numero de gemas iniciales
 * @param v_x, v_y: Coordenadas iniciales de la barra de vida
 * @param g_x, g_y: Coordenadas iniciales de las gemas
 */
Atributos::Atributos(int vidas, vector<ObjDibujable*>* mundo) : ObjDibujable("Atributos", mundo){

    this-> vidas = vidas; //Número de vidas iniciales

    this-> gemas=0; //Número de gemas iniciales

    //POSICION INICIAL BARRA VIDAS (esquina inferior izquierda de la barra)
    this-> v_x = 820;
    this-> v_y = 500;

    //POSICION INICIAL GEMAS CONSEGUIDAS
    this-> g_x = 820;
    this-> g_y = 400;

}


/**
 * @brief Funcion que incrementa el numero de gemas
 * @param gemas: numero de gemas
 */
void Atributos::ganogema(){

    gemas+=1;

}


/**
 * @brief Funcion que obtiene el numero de gemas
 * @return gemas: devuelve el numero de gemas
 */
int Atributos::getGemas(){

    return gemas;
}


/**
 * @brief Funcion que incrementa el numero de vidas
 * @param vidas: numero de vidas
 */
void Atributos::ganovida(){

    if (vidas<6){  //HASTA 6 VIDAS MAX, no ganas más aunque las cojas

    vidas+=1;

    }
}

void Atributos::setVidas(int n){

   vidas = n;
}


/**
 * @brief Funcion que decrementa el numero de vidas
 * @param vidas: numero de vidas
 */
void Atributos::pierdovida(){

    vidas-=1;
}


/**
 * @brief Funcion que obtiene el numero de vidas
 * @return gemas: devuelve el numero de vidas
 */
int Atributos:: getVidas(){

    return vidas;

}

/**
 * @brief Funcion que define la forma de dibujar los objetos de la clase Atributos
 */
void Atributos::DibujaGL() const{

    glPushMatrix();


    char static label[100];


////////ESCRIBE "GEMAS":

                        glColor3f (1, 1, 1);
                        sprintf (label,"GEMAS: ");
                        glRasterPos2f (g_x, g_y+30);

                        for (int i = 0; i < strlen(label); i++){
                          glutBitmapCharacter (GLUT_BITMAP_HELVETICA_12, label[i]);   // Escribe las letras en tamaño medio
                        }



 ////DIBUJA VIDAS:

    if (vidas>0 && vidas<=6){   //HASTA 6 VIDAS MAX :


        ////////ESCRIBE "VIDA":

                                glColor3f (1, 1, 1);
                                sprintf (label,"VIDA: ");
                                glRasterPos2f (v_x, v_y+40);

                                unsigned int i;
                                for (i = 0; i < strlen(label); i++){
                                  glutBitmapCharacter (GLUT_BITMAP_HELVETICA_12, label[i]);   // Escribe las letras en tamaño medio
                                }

      ///RECUADRO ALREDEDOR:
        glColor3f(0,0,0.5);  //Azul molón
        glBegin( GL_QUADS );
                 glVertex2i(v_x-5,v_y-5);           //Esquina 1       4 ------------------- 3
                 glVertex2i(v_x + 125, v_y-5);      //Esquina 2         |                  |
                 glVertex2i(v_x + 125, v_y+35);     //Esquina 3         |                  |
                 glVertex2i(v_x-5,v_y+35);          //Esquina 4       1 ------------------- 2
         glEnd();

         glColor3f(0,0,0);   //Negro
         glBegin( GL_QUADS );
                glVertex2i(v_x, v_y);               //Esquina 1        --4--------------3--
                glVertex2i(v_x + 120, v_y);         //Esquina 2        | |              | |
                glVertex2i(v_x + 120 ,v_y+30);      //Esquina 3        | |              | |
                glVertex2i(v_x, v_y+30);            //Esquina 4        --1--------------2--
          glEnd();


      ////BARRITA VIDA:
        glColor3f(1,0,0);  //Rojo sangre (es tomate)
        glBegin( GL_QUADS );
               glVertex2i(v_x, v_y);                //Esquina 1       4 -----------3--------
               glVertex2i(v_x + 20*vidas, v_y);     //Esquina 2         |||||||||||        |
               glVertex2i(v_x + 20*vidas ,v_y+30);  //Esquina 3         |||||||||||        |
               glVertex2i(v_x, v_y+30);             //Esquina 4       1 -----------2--------
         glEnd();


       }

    else{ // NO QUEDAN VIDAS, HAS MUERTO


        ////////ESCRIBE "¡HAS MUERTO!":

                sprintf (label,"HAS MUERTO...");
                glRasterPos2f (820, 480);

                for (int i = 0; i < strlen(label); i++){
                         glutBitmapCharacter (GLUT_BITMAP_HELVETICA_18, label[i]);   // Escribe las letras en tamaño medio
                }

        /////////////////TEXTURA ATRIBUTOS//////////////////////////////////////////////////////////////////////

               //VARIABLES TEXTURA
               GLuint mitextura; //texture
               int ancho = 100; // imagen en disco PIXELS
               int alto = 100;  // imagen en disco PIXELS
               static unsigned char * data_tex;

               glEnable(GL_TEXTURE_2D); //Habilita Texturas 2D

               // LEE IMAGEN  //////////////////////////

                       FILE * file;

                               file = fopen( "calavera.bmp", "r" );  //MI ARCHIVO que se llama "primer_heroe"

                               if (file == NULL ){
                                   cout<<"No carga textura heroe"<<endl;

                               }

                       data_tex = (unsigned char *)malloc(ancho*alto*5);
                       fread( data_tex, ancho * alto * 5, 1, file );
                       fclose( file );

               // CARGA IMAGEN  ////////////////////////

                       glGenTextures(1, &mitextura);
                       glBindTexture(GL_TEXTURE_2D,mitextura);

                       glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, alto, ancho, 0, GL_BGR_EXT, GL_UNSIGNED_BYTE, data_tex);
                       glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
                       glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
                       glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
                       glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);


               // PONE TEXTURA EN EL CUADRADO //////////////////////////
                       // VERTEX = Tamaño del cuadrado
                       //  TEXTCOORD = Colocación de la Textura (Desplazado todo 0.2 en eje X !!!  Para corregir el error que me daba de desplazada)


                    glBegin( GL_QUADS );
                        glTexCoord2d(0.0 + 0.2 ,0.0);   glVertex2i(v_x,v_y);
                        glTexCoord2d(0.0 + 0.2 ,1.0);   glVertex2i(v_x,v_y+70);
                        glTexCoord2d(1.0 + 0.2 ,1.0);   glVertex2i(v_x+70,v_y+70);
                        glTexCoord2d(1.0 + 0.2 ,0.0);   glVertex2i(v_x+70,v_y);
                     glEnd();

                     glFlush();


            glPopMatrix(); //End drawing map

            glDisable(GL_TEXTURE_2D);  //Deshabilito Textura 2D

            free(data_tex);
        }


////DIBUJA GEMAS:

            glColor3f(1,1,1); //Blanco de fondo


            /////////////////TEXTURA GEMA//////////////////////////////////////////////////////////////////////

                   //VARIABLES TEXTURA
                   GLuint mitextura; //texture
                   int ancho = 40; // imagen en disco PIXELS
                   int alto = 40;  // imagen en disco PIXELS
                   static unsigned char * data_tex;

                   glEnable(GL_TEXTURE_2D); //Habilita Texturas 2D

                   // LEE IMAGEN  //////////////////////////

                           FILE * file;

                                   file = fopen( "gema40.bmp", "r" );

                                   if (file == NULL ){
                                       cout<<"No carga textura gema"<<endl;

                                   }

                           data_tex = (unsigned char *)malloc(ancho*alto*3);
                           fread( data_tex, ancho * alto * 3, 1, file );
                           fclose( file );

                   // CARGA IMAGEN  ////////////////////////

                           glGenTextures(1, &mitextura);
                           glBindTexture(GL_TEXTURE_2D,mitextura);

                           glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, alto, ancho, 0, GL_BGR_EXT, GL_UNSIGNED_BYTE, data_tex);
                           glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
                           glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
                           glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
                           glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);


                   // PONE TEXTURA EN EL CUADRADO //////////////////////////
                           // VERTEX = Tamaño del cuadrado
                           //  TEXTCOORD = Colocación de la Textura (Desplazado todo 0.2 en eje X !!!  Para corregir el error que me daba de desplazada)


                           if(gemas>0){ //Al menos UNA Gema (en la posición inicial)

                               glBegin( GL_QUADS );
                                       glTexCoord2d(0.0 + 0.4 ,0.0);   glVertex2i(g_x    , g_y);
                                       glTexCoord2d(0.0 + 0.4 ,1.0);   glVertex2i(g_x    , g_y+20);
                                       glTexCoord2d(1.0 + 0.4 ,1.0);   glVertex2i(g_x+20 , g_y+20);
                                       glTexCoord2d(1.0 + 0.4 ,0.0);   glVertex2i(g_x+20 , g_y);
                               glEnd();

                           }

                           if (gemas>1){ //Al menos DOS Gemas (dibuja la segunda a x+30)

                               glBegin( GL_QUADS );
                                       glTexCoord2d(0.0 + 0.4 ,0.0);   glVertex2i(g_x + 30 , g_y);
                                       glTexCoord2d(0.0 + 0.4 ,1.0);   glVertex2i(g_x + 30 , g_y+20);
                                       glTexCoord2d(1.0 + 0.4 ,1.0);   glVertex2i(g_x+50   , g_y+20);
                                       glTexCoord2d(1.0 + 0.4 ,0.0);   glVertex2i(g_x+50   , g_y);
                               glEnd();

                           }

                           if (gemas>2){ //Al menos TRES Gemas (dibuja la tercera a x+60)

                               glBegin( GL_QUADS );
                                       glTexCoord2d(0.0 + 0.4 ,0.0);   glVertex2i(g_x + 60 , g_y);
                                       glTexCoord2d(0.0 + 0.4 ,1.0);   glVertex2i(g_x + 60 , g_y+20);
                                       glTexCoord2d(1.0 + 0.4 ,1.0);   glVertex2i(g_x+80   , g_y+20);
                                       glTexCoord2d(1.0 + 0.4 ,0.0);   glVertex2i(g_x+80   , g_y);
                               glEnd();

                           }

                           if (gemas>3){ //Al menos CUATRO Gemas (dibuja la cuarta a x+90)

                               glBegin( GL_QUADS );
                                       glTexCoord2d(0.0 + 0.4 ,0.0);   glVertex2i(g_x + 90 , g_y);
                                       glTexCoord2d(0.0 + 0.4 ,1.0);   glVertex2i(g_x + 90 , g_y+20);
                                       glTexCoord2d(1.0 + 0.4 ,1.0);   glVertex2i(g_x+110  , g_y+20);
                                       glTexCoord2d(1.0 + 0.4 ,0.0);   glVertex2i(g_x+110  , g_y);
                               glEnd();

                           }

                           if (gemas>4){ //Al menos CINCO Gemas (dibuja la quinta a x+120)

                               glBegin( GL_QUADS );
                                       glTexCoord2d(0.0 + 0.4 ,0.0);   glVertex2i(g_x + 120 , g_y);
                                       glTexCoord2d(0.0 + 0.4 ,1.0);   glVertex2i(g_x + 120 , g_y+20);
                                       glTexCoord2d(1.0 + 0.4 ,1.0);   glVertex2i(g_x+ 140  , g_y+20);
                                       glTexCoord2d(1.0 + 0.4 ,0.0);   glVertex2i(g_x+ 140  , g_y);
                               glEnd();

                           }

                           if (gemas>5){ //Al menos SEIS Gemas (dibuja la sexta a x+150)

                               glBegin( GL_QUADS );
                                       glTexCoord2d(0.0 + 0.4 ,0.0);   glVertex2i(g_x + 150 , g_y);
                                       glTexCoord2d(0.0 + 0.4 ,1.0);   glVertex2i(g_x + 150 , g_y+20);
                                       glTexCoord2d(1.0 + 0.4 ,1.0);   glVertex2i(g_x+ 170  , g_y+20);
                                       glTexCoord2d(1.0 + 0.4 ,0.0);   glVertex2i(g_x+ 170  , g_y);
                               glEnd();

                           }


                           ///////////////////////////////////////////////////////////////////////////////////////



       ///Dibuja Cthulhu:

                  free(data_tex);

                  /////////////////TEXTURA Cthulhu//////////////////////////////////////////////////////////////////////

                            glColor3f(1,1,1); //Blanco de fondo

                                      // LEE IMAGEN  //////////////////////////

                                            ancho = 100;
                                            alto = 100;


                                                      file = fopen( "cthulhu.bmp", "r" );

                                                      if (file == NULL ){
                                                          cout<<"No carga textura cthulhu"<<endl;

                                                      }

                                              data_tex = (unsigned char *)malloc(alto*ancho*3);
                                              fread( data_tex, alto*ancho * 3, 1, file );
                                              fclose( file );

                                      // CARGA IMAGEN  ////////////////////////

                                              glGenTextures(1, &mitextura);
                                              glBindTexture(GL_TEXTURE_2D,mitextura);

                                              glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, alto, ancho, 0, GL_BGR_EXT, GL_UNSIGNED_BYTE, data_tex);
                                              glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
                                              glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
                                              glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
                                              glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);


                                      // PONE TEXTURA EN EL CUADRADO //////////////////////////
                                              // VERTEX = Tamaño del cuadrado
                                              //  TEXTCOORD = Colocación de la Textura (Desplazado todo 0.2 en eje X !!!  Para corregir el error que me daba de desplazada)


                                           glBegin( GL_QUADS );
                                               glTexCoord2d(0.0 + 0.2 ,0.0);   glVertex2i(830,5);
                                               glTexCoord2d(0.0 + 0.2 ,1.0);   glVertex2i(830,5+150);
                                               glTexCoord2d(1.0 + 0.2 ,1.0);   glVertex2i(830+150,5+150);
                                               glTexCoord2d(1.0 + 0.2 ,0.0);   glVertex2i(830+150,5);
                                            glEnd();

         glFlush();


         glPopMatrix(); //End drawing map

         glDisable(GL_TEXTURE_2D);  //Deshabilito Textura 2D

         free(data_tex);


     ///////////////////////////////////////////////////////////////////////////////////////




}
