#ifndef TRAMPA_H
#define TRAMPA_H

#include <objdibujable.h>


/** Clase Trampa: Gestiona las trampas en los mapas
    Hereda de la clase ObjDibujable  */

class Trampa : public ObjDibujable
{
public:
    Trampa(int tipo, int x, int y, vector<ObjDibujable*>* mundo);  // Constructor Trampa

    void DibujaGL() const;                                         // Encargada de dibujar los objetos de la clase
    void eliminar();
    bool getEstadoTrampa();                                        // Indica en que estado se encuentra la trampa.
    int getTipoTrampa();                                           // Proporciona el tipo de trampa
    void simular();

    int tipo;                                                      // Tipo de trampa. 1 = Trampa normal.  2 = Trampa compuerta.
    bool activa;                                                   // Estado de la trampa. ACTIVA = true,  DESACTIVADA = false
    int turno;
};

#endif // TRAMPA_H
