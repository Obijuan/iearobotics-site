#ifndef MALO_H
#define MALO_H

#include <string>
#include <iostream>
#include <objdibujable.h>
#include <GL/glut.h>

using namespace std;


/** Clase Malo: Gestiona a los enemigos, estado, movimiento, colisiones...
    Hereda de la clase ObjDibujable  */

class Malo : public ObjDibujable
{
public:

    Malo(int x, int y, int v_malo, int tipo, vector<ObjDibujable*>* mundo);  // Constructor Malo

    void DibujaGL() const;                                                   // Encargada de dibujar los objetos de la clase
    void eliminar();
    void simular();
    bool getEstadoMalo();                                                    // Indica el estado de los malos (vivo o muerto)
    void getXYMira(int &, int &,int &);                                      // Obtiene las coordenadas espaciales y la direccion hacia la que mira el malo (x,y, m_malo)

    int turno;                                                               // Variable que indica cuando se activa el turno de los malos
    bool malo_vivo;                                                          // Guarda el estado del heroe. Si muere -> malo_vivo=false
    int tipo;                                                                // Tipo de malo. En función del tipo se dibujan de distinta manera y tienen un numero de vidas
    int v_malo;                                                              // Gestiona las vidas de los malos
    int m_mira;                                                              // Indica hacia donde mira el malo ( 0 - 3 ) en sentido agujas del reloj

                /// -----___0___-----//
                /// -----|     |-----//
                /// ---3-|     |-1---//
                /// -----|_____|-----//
                /// --------2--------//


};


#endif // MALO_H
