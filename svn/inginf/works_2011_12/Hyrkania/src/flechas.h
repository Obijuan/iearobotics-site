#ifndef FLECHAS_H
#define FLECHAS_H

#include <string>
#include <iostream>
#include <objdibujable.h>
#include <GL/glut.h>


/** Clase Flechas: Define las flechas disparadas por el heroe
    Hereda de la clase ObjDibujable  */

class Flechas : public ObjDibujable
{
public:

    Flechas(vector<ObjDibujable*>* mundo);  // Constructor Flechas

    void DibujaGL() const;                  // Encargada de dibujar los objetos de la clase
    void eliminar();                        // Elimina la flecha cuando termina el disparo
    void disparar();                        // Gestiona la posición y dirección de la flecha
    void simular();                         // Simula el movimiento y colisiones de la flecha

    bool flecha_volando;                    // Indica si se ha disparado o no una flecha. true = la flecha aún está en el aire y no se ha chocado.
    int f_mira;                             // Hacia donde mira la flecha, igual que el héroe ( 0 - 3 ) en sentido agujas del reloj

            /// -----___0___----- //
            /// -----|     |----- //
            /// ---3-|     |-1--- //
            /// -----|_____|----- //
            /// --------2-------- //

};
#endif // FLECHAS_H
