#include "malo.h"
#include <string>
#include <GL/glut.h>
#include <iostream>
#include <stdio.h>
#include <malloc.h>

/**
 * @brief Constructor de la clase Malo. Inicializa los parametros de la siguiente forma.
 * @param x, y: Coordenadas iniciales del malo
 * @param tipo: Tipo de malo.
 * @param v_malo: Inicializa vidas del malo.
 * @param turno: Inicia turno del malo a cero.
 * @param m_mira: Inicialmente el malo mira para arriba.
 * @param malo_vivo: Inicialmente el malo esta vivo... pero no por mucho tiempo!
 */
Malo::Malo(int x, int y, int v_malo, int tipo, vector<ObjDibujable*>* mundo):ObjDibujable("Malo", mundo) {

    this->x=x;
    this->y=y;

    this->v_malo=v_malo;

    this->malo_vivo = true;

    this->turno=0;

    this->tipo=tipo;

    this->m_mira=0;

}


/**
 * @brief Funcion que obtiene el estado de el malo
 * @return malo_vivo: devuelve el parametro malo_vivo
 */
bool Malo:: getEstadoMalo(){

    return malo_vivo;
}

/**
 * @brief Funcion que obtiene las coordenadas y hacia dónde mira el malo
 * @return x, y, m_mira.
 */
void Malo:: getXYMira(int &x, int &y,int &mira){

    x=this->x;
    y=this->y;
    mira=this->m_mira;

}


/**
 * @brief Funcion que dibuja al malo en el mapa con sus texturas
 */
void Malo::DibujaGL () const {


    glPushMatrix();

     // Calcula limites del malo
     int xi,yi,xf,yf;
     this->getBoundaries(xi,yi,xf,yf);

     if (malo_vivo){ glColor3f(1,1,1);}  /// Esta vivo (blanco)
     if (!malo_vivo){ glColor3f(0,0,1);} /// Ha muerto (rojo)

  // TEXTURAS MALOS

     // Variables textura
     GLuint mitextura;
     int ancho = 40; // dimension en PIXELS de la imagen
     int alto = 40;  // dimension en PIXELS de la imagen
     static unsigned char * data_tex;

     glEnable(GL_TEXTURE_2D); // Habilita Texturas 2D

     // LEE IMAGEN
            FILE * file;

             switch (tipo){

                   case 0:     // ESQUELETO MAGO

                        file = fopen( "esqueleto_mago.bmp", "r" );

                        if (file == NULL ){
                                cout<<"No carga textura equeleto_mago"<<endl;
                        }

                        break;

                   case 1:     // MAGO

                        file = fopen( "mago40.bmp", "r" );

                        if (file == NULL ){
                              cout<<"No carga textura mago"<<endl;
                        }

                        break;

                    case 2:      // ESQUELETO

                        file = fopen( "esqueleto40.bmp", "r" );

                        if (file == NULL ){
                            cout<<"No carga textura esqueleto"<<endl;
                        }

                        break;


                    case 3:     // GOBLIN

                        file = fopen( "goblin40.bmp", "r" );  //MI ARCHIVO que se llama "primer_heroe"

                        if (file == NULL ){
                            cout<<"No carga textura heroe"<<endl;
                        }

                        break;

                    case 4:     // DRAGON!

                       if ((m_mira==0)|(m_mira==1)){

                            file = fopen( "dragon1_40.bmp", "r" );
                        }

                       if ((m_mira==2)|(m_mira==3)){

                            file = fopen( "dragon3_40.bmp", "r" );
                        }


                        if (file == NULL ){
                            cout<<"No carga textura dragón"<<endl;
                        }

                     break;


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

    glDisable(GL_TEXTURE_2D);  // Desabilito Textura 2D

    free(data_tex);             // Libero Memoria


}


/**
 * @brief Funcion que se encarga de simular el movimiento, colisiones y el turno de el malo.
 * @brief La simulacion dependera de el temporizador, de si esta o no en el turno de el malo
*/
void Malo::simular(){

    int t_x = x;
    int t_y = y;

  if(malo_vivo){ /// Solo si esta vivo el malo

  // EN CUALQUIER TURNO (cada pulso de nuestro temporizador) ------------------------

    // Chequeo colisiones con FLECHA

    if (collisionWith( (*mundo)[11] )){  //Si colisionas con FLECHAS

        v_malo-=1;

        (*mundo)[11]->eliminar(); // Elimina la flecha

        if ( v_malo <= 0){  // Comprueba cuantas vidas le quedan al malo

            eliminar();  // HA MUERTO EL MALO!! :O  Elimina al malo
        }

    }


    if(turno<25){ // Si no han pasado 25 intervalos de temporizacion, incrementamos variable turno.

         turno++;
    }


  /// TURNO DEL MALO -----------------------------------------------------------------

    if (turno==25){ // Si han pasado 25 intervalos de temporización, el Malo actúa (se mueve, ataca)

        turno=0;

        /// Funciones para el MOVIMIENTO del malo:

        int m = (rand()%4); // El movimiento sera en una direccion aleatoria

        switch(m){

        case 3:
                x-=10; // Traslada malo en eje X (<- IZQ)
                m_mira=3;
                break;
        case 1:
                x+=10; // Traslada malo en eje X (-> DCHA)
                m_mira=1;
                break;

        case 0:
                y+=10;  // Traslada malo en eje Y (ARRIBA)
                m_mira=0;
                break;

        case 2:
                y-=10; // Traslada malo en eje Y (ABAJO)
                m_mira=2;
                break;

        }


        // Disparo de los HECHIZOS si es un malo final (tipos 1 y 4)

        if (tipo==0 | tipo==1 | tipo==4){

            for (unsigned int i=0;i<mundo->size();i++){

                 if ( ((*mundo)[i])->getName() == "Hechizo" ){

                       (*mundo)[i]->disparar(); //El Objeto HECHIZO está en el vector mundo[i]
                 }
            }

        }


        // CHEQUEO COLISIONES de malo cuando esta en su TURNO

        for (unsigned int i=0;i<mundo->size();i++){

            // Chequeo colisiones con los MUROS de la mazmorra
            if ( ((*mundo)[i])->getName() == "Muro" ){
                           if (collisionWith( (*mundo)[i] )){  //Si colisiona, no se mueve

                                    x=t_x;
                                    y=t_y;

                           }
            }

            // Chequeo colisiones con HEROE
             if ( ((*mundo)[i])->getName() == "Heroe" ){
                   if (collisionWith((*mundo)[i])){

                             (*mundo)[0]->pierdovida();  // El malo ataca al heroe si este colisiona en el turno de malo
                   }

                   // Comprobacion de si sigue el heroe con vida (por si un malo te ha herido)
                   if ( (*mundo)[0]->getVidas() <= 0){  // Mira en Atributos cuantas vidas te quedan

                       (*mundo)[10]->eliminar(); ;  // HAS MUERTO!! :O  Elimina al heroe (mundo[10])
                   }

            }
        }
    }

  }
}

/**
 * @brief Funcion que elimina al malo cuando ha muerto. Pone la variable malo_vivo a "false".
 */
void Malo::eliminar()
{
    this -> malo_vivo = false;
    setHeight(0);
    setWidth(0);
    this->x=-20;
    this->y=-20;
}

