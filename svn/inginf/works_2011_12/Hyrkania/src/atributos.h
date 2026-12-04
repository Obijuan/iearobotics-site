#ifndef ATRIBUTOS_H
#define ATRIBUTOS_H

#include <objdibujable.h>


/** Clase Atributos: Define los atributos que gana/pierde el heroe
    Hereda de la clase ObjDibujable  */

class Atributos : public ObjDibujable
{
public:

    Atributos(int, vector<ObjDibujable*>* mundo);  // Constructor Atributos. El primer entero es el numero de vidas

    void DibujaGL() const;                         // Encargada de dibujar los objetos de la clase
    void ganovida();                               // Añade vida a la barra de vidas del heroe
    void pierdovida();                             // Quita vida a la barra de vidas del heroe
    int getVidas();                                // Obtiene el numero de vidas actuales
    void ganogema();                               // Administra las gemas recogidas por el heroe
    int getGemas();                                // Obtiene el numero de gemas actuales
    void setVidas(int);                            // Modifica el numero de vidas del heroe

    int vidas;                                     // Numero de vidas
    int gemas;                                     // Numero de gemas
    int v_x;                                       // Posición x de la barra de atributos
    int v_y;                                       // Posicion y de la barra de atributos
    int g_x;                                       // Posicion x de las gemas
    int g_y;                                       // Posicion y de las gemas

};

#endif // ATRIBUTOS_H
