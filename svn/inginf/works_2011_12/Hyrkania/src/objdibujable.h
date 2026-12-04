#ifndef OBJDIBUJABLE_H
#define OBJDIBUJABLE_H

#include <GL/glut.h>
#include <string>
#include <vector>
#include <iostream>
#include <math.h>

using namespace std;


/** Clase ObjDibujable: Gestiona lo relacionado con la representación gráfica,
                        y situación en pantalla de los objetos de las clases
                        que heredan de la misma.  */

class ObjDibujable
{

public:
    ObjDibujable(string nombre, vector<ObjDibujable*>* mundo){  // Constructor ObjDibujable
             this->nombre = nombre;
             this->mundo = mundo;
    }


    /** A continuacion se muestran las funciones virtuales que se implementaran en cada una de las clases hijas de la clase ObjDibujable.
        Estas se han explicado en las cabeceras de los .h y detalladamente en los .cpp */

    virtual void DibujaGL() const = 0;
    virtual void pressedKey(unsigned char){}
    virtual void simular(){}

    virtual void getXYMira(int &, int &,int &){}
    virtual bool getEstadoHeroe(){}
    virtual bool getEstadoMalo(){}
    virtual bool getEstadoTrampa(){}
    virtual int  getTipoTrampa(){}
    virtual int getVidas(){}
    virtual int getGemas(){}

    virtual void setVidas(int){}

    virtual void eliminar(){}

    virtual void ganovida(){}
    virtual void pierdovida(){}
    virtual void ganogema(){}
    virtual void disparar(){}

    void getBoundaries(int & xi, int & yi, int & xf, int & yf) const;  // Obtiene los límites del objeto
    void setWidth(int w){x_size = w/2;}                                // Obtiene y guarda el ancho del objeto
    void setHeight(int h){y_size = h/2;}                               // Obtiene y guarda el alto del objeto
    string getName(){return nombre;}                                   // Obtiene el nombre del objeto

    vector<ObjDibujable*>* mundo;                                      // Vector que punteros que apunta a cada uno de los objetos del mundo
    int tipo;                                                          // Tipo de alguno de los objetos


protected:

     bool collisionWith(ObjDibujable* obj, int & c);                   // Funcion que calcula las colisiones de los objetos, con la direccion
     bool collisionWith(ObjDibujable* obj);                            // Funcion que calcula las colisiones de los objetos, sin la direccion

     /// Coordenadas centro del objeto:
     int x;                                                            // Posición del objeto en eje x
     int y;                                                            // Posición del objeto en eje y

     string nombre;                                                    // Nombre objeto dibujable
     int x_size;                                                       // Lo que ocupa en el eje X el objeto
     int y_size;                                                       // Lo que ocupa en el eje Y el objeto


};

#endif // OBJDIBUJABLE_H
