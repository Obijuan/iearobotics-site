#include "vidas.h"

/**
 * @brief Constructor de la clase Vidas. Inicializa los parametros de la siguiente forma.
 * @param x, y: Coordenadas iniciales de los corazoncitos
 * @param alto, ancho: dimensiones que ocupan los corazoncitos
 */
Vidas::Vidas(int x, int y, vector<ObjDibujable *> *mundo):ObjDibujable("Vidas", mundo){

    this-> x = x;        //Posicion X del punto de vida
    this-> y = y;        //Posicion Y del punto de vida

    this ->ancho = 8;            // Lo que ocupa
    this ->alto =  6;

    setHeight(ancho);  //Ancho del punto de vida
    setWidth(alto);   //Alto del punto de vida


}


/**
 * @brief Funcion que dibuja los puntos de vida en el mapa, seran poligonos con forma de corazon
 */
void Vidas::DibujaGL() const{

    glPushMatrix();

    // Dibuja el punto de Vida

    glColor3f(1,0,0);  // ROJO

    glBegin(GL_POLYGON);

                glVertex2i(x    , y - 8);   // Vertice 1     |    5__  __3      |
                glVertex2i(x + 8, y    );   // Vertice 2     |    /  \/  \      |
                glVertex2i(x + 4, y + 4);   // Vertice 3     |  6/    4   \ 2   |
                glVertex2i(x    , y    );   // Vertice 4     |    \      /      |
                glVertex2i(x - 4, y + 4);   // Vertice 5     |     \    /       |
                glVertex2i(x - 8, y    );   // Vertice 6     |      \__/1       |

    glEnd();

    glPopMatrix(); //End drawing map

}


/**
 * @brief Funcion que elimina el corazoncito cuando el heroe lo ha cogido.
 */
void Vidas::eliminar(){

    setHeight(0);
    setWidth(0);
    this -> x=-20; //Se van muy lejos :P
    this -> y=-20;
}


