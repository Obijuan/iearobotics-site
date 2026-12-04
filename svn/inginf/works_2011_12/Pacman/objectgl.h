#ifndef OBJECTGL_H
#define OBJECTGL_H

#include <string>
#include <vector>

#include <GL/glut.h>

using namespace std;

class ObjectGL
{
public:
         // Constructor y Destructor
         ObjectGL(string name, vector<ObjectGL*>* world)
         {
                  this->name = name;
                  this->world = world;
         }
         virtual ~ObjectGL(){}

         // Funciones
         virtual void drawGL() const = 0;
         virtual void pressedKey(int k){}
         virtual void simulate(){}
         virtual void perderLife(){}
         virtual void death(){}
         virtual void resurrection(){}
         virtual void SetModeAttack(bool on){}
         virtual bool GetModeAttack(){}

         virtual void AddPoints(){}

         virtual void AddCoin(){}
         virtual void ResetCoins(){}

         virtual double GetScore(){}
         virtual void GhostPoints(){}
         virtual void SetName(string nombre){}
         virtual string GetName(){}
         virtual void FicherosSalida(){}
         virtual void FicherosEntrada(){}

         virtual int GetNumMonedas(){}
         virtual void SetNumMonedas(int num){}

         virtual void SetCogida(bool cogida){}



         void getBoundaries(int & xi, int & yi, int & xf, int & yf) const;
         void setXY(int x, int y){this->x=x; this->y=y;}
         void setWidth(int w){x_size = w/2;}
         void setHeight(int h){y_size = h/2;}
         string getName(){return name;}

protected:

         bool collisionWith(ObjectGL* obj, int & c);
         bool collisionWith(ObjectGL* obj);

         // Atributos
         vector<ObjectGL*>* world;
         string name;
         int x,y; //coordinates of the center of the object
         int x_size; //width/2
         int y_size; //height/2
         bool especial;   // Variable para hacer un muro especial


};

#endif // OBJECTGL_H

