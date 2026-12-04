#include "mensaje.h"
#include <string.h>
#include <stdio.h>

/**
 * @brief Constructor de la clase Mensaje. Inicializa los parametros de la siguiente forma.
 * @param x, y: Coordenadas iniciales de los mensajes
 * @param tipo: El mensaje que quieres mostrar de los que tenemos
 */
Mensaje::Mensaje(int x, int y, int tipo,vector<ObjDibujable *> *mundo):ObjDibujable("Mensaje",mundo)
{
    this->x=x;
    this->y=y;
    this->tipo=tipo;
}

/**
 * @brief Funcion que dibuja los mensajes
 */
void Mensaje:: DibujaGL()const {

    if (tipo==1){
        glPushMatrix();
        char static cadena[100]; // Cadena auxiliar

        // Escribe el texto en amarillo
        glColor3f (1, 1, 0);
        sprintf (cadena, "!!VICTORIA!!");
        glRasterPos2f (x, y);
        unsigned int i;
        for (i = 0; i < strlen (cadena); i++){
            glutBitmapCharacter (GLUT_BITMAP_TIMES_ROMAN_24, cadena[i]);  // Escribe las letras en tamaño grande
        }

        glPopMatrix(); //End drawing map
    }

    if (tipo==2){
        glPushMatrix();
        char static cadena[100];

        // Escribe el texto en amarillo
        glColor3f (1, 1, 0);
        sprintf (cadena, "!!Lo Lograste!! Con las Gemas de Dragon Hyrkania sera liberada...");
        glRasterPos2f (x, y);
        unsigned int i;
        for (i = 0; i < strlen (cadena); i++){
            glutBitmapCharacter (GLUT_BITMAP_TIMES_ROMAN_24, cadena[i]); /// Escribe las letras en tamaño grande
        }

        glPopMatrix(); //End drawing map
    }
}
