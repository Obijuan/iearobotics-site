#ifndef HECHIZO_H
#define HECHIZO_H

#include <string>
#include <iostream>
#include <objdibujable.h>
#include <GL/glut.h>


/** Clase Hechizo: Define los hechizos, ataque de los enemigos finales de cada mapa
    Hereda de la clase ObjDibujable  */

class Hechizo: public ObjDibujable
{
public:

    Hechizo(int hechizo_mira, vector<ObjDibujable*>* mundo);  // Constructor Flechas

    void DibujaGL() const;                                    // Encargada de dibujar los objetos de la clase
    void eliminar();                                          // Elimina el hechizo una vez que ha terminado su lanzamiento
    void disparar();                                          // Define la dirección y posición desde la que sale el hechizo
    void simular();                                           // Simula el lanzamiento del hechizo, movimiento, colisiones

    bool hechizo_volando;                                     // Indica si se ha lanzado un hechizo o no. true = la flecha aún está en el aire y no se ha chocado.

    int hechizo_mira;                                         // Hacia donde mira el hechizo, igual que el héroe ( 0 - 3 ) en sentido agujas del reloj

        /// -----___0___-----//
        /// -----|     |-----//
        /// ---3-|     |-1---//
        /// -----|_____|-----//
        /// --------2--------//

};

#endif // HECHIZO_H
