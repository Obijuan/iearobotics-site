#include "text.h"

Text::Text(int x, int y, char text, vector<ObjectGL*>* world):ObjectGL("Text", world)
{
    this->x=x;
    this->y=y;
    this->text=text;
}


void Text::drawGL() const
{
    glPushMatrix();
    char static label[100];

    glColor3f (1, 1, 1);
    char mi_char;
    mi_char = text;
    sprintf (label,"%c", mi_char); // Aquí está el problema
    // Quiero que escriba algo (text) que se le pase en el constructor
    glRasterPos2f (x,y);

    unsigned int j;
    for (j = 0; j < strlen (label); j++)
      glutBitmapCharacter (GLUT_BITMAP_HELVETICA_18, label[j]);   // Escribe las letras en tamaño grande


     glPopMatrix(); //End drawing map
}
void Text::simulate(){}
