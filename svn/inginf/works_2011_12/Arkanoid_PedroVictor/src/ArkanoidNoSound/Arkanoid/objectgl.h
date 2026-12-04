#ifndef OBJECTGL_H
#define OBJECTGL_H

#include <string>
#include <vector>

#include <GL/glut.h>

using namespace std;

//!Clase padre ObjectGL
class ObjectGL
{
public:

        /*!\brief Constructor.
          \param name Nombre tipo de objeto.
          \param *world Vector de punteros ObjectGL donde se guardará el ladrillo.
        */
         ObjectGL(string name, vector<ObjectGL*>* world){
                  this->name = name;
                  this->world = world;
         }

         //!\brief Destructor.
         virtual ~ObjectGL(){}

         // Las siguientes funciones virtuales están explicadas en sus respectivas clases.

         virtual void drawGL() const = 0;
         virtual void pressedKey(unsigned char){}
         virtual void simulate(){}
         virtual void eliminar(){}

         virtual void gainlife(){}
         virtual void loselife(){}
         virtual void disparar(int){}
         virtual void setVB(){}
         virtual int Getx(){}
         virtual void CheckBricks(int &){}
         virtual void CheckLife(int &){}


         /*!\brief Calcula los vertices del objeto según las dimensiones dadas y en el espacio indicado.
           \return Devuelve por referencia los vertices.
         */
         void getBoundaries(int & xi, int & yi, int & xf, int & yf) const;

         //!\brief Carga el valor de x e y.
         void setXY(int x, int y){this->x=x; this->y=y;}

         //!\brief Carga el valor de la mitad de la anchura en x_size.
         void setWidth(int w){x_size = w/2;}

         //!\brief Carga el valor de la mitad de la altura en y_size.
         void setHeight(int h){y_size = h/2;}

         //!\brief Devuelve el nombre del tipo de objeto.
         string getName(){return name;}

         //!\param *world Vector de punteros ObjectGL donde se guardarán los objetos del nivel.
         vector<ObjectGL*>* world;

         //!\param tipo Guarda el tipo del Bonus o Ladrillo.
         int tipo;

         /*!Métodos comprobadores de colisión, devuelven un valor c según
            el lado de la colisión.

                c = 1 -> Colisión superior.
                c =-1 -> Colisión inferior.
                c = 2 -> Colisión por la derecha.
                c =-2 -> Colisión por la izquierda.
                c = 0 -> No hay colisión.
         */
         bool collisionWith(ObjectGL* obj, int & c);
         bool collisionWith(ObjectGL* obj);

         //!\param name Guarda el nombre del tipo de objeto.
         string name;

         //!\param x Coordenda x del centro del objeto.
         //!\param y Coordenda y del centro del objeto.
         int x,y;

         //!\param x_size Anchura/2
         int x_size;

         //!\param y_size Altura/2
         int y_size;

};

#endif // OBJECTGL_H
