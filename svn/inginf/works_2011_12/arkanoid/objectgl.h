#ifndef OBJECTGL_H
#define OBJECTGL_H

#include <string>
#include <vector>

#include <GL/glut.h>

using namespace std;

class ObjectGL
{
public:
	 ObjectGL(string name, vector<ObjectGL*>* world){
		  this->name = name;
		  this->world = world;
	 }
	 virtual ~ObjectGL(){}
	 virtual void drawGL() const = 0;
	 virtual void pressedKey(unsigned char k){}
	 virtual void simulate(){}

	 void getBoundaries(int & xi, int & yi, int & xf, int & yf) const;
	 void setXY(int x, int y){this->x=x; this->y=y;}
	 void setWidth(int w){x_size = w/2;}
	 void setHeight(int h){y_size = h/2;}
	 string getName(){return name;}

protected:

	 //c = 1 -> top collision
	 //c = -1 -> bottom collision
	 //c = 2 -> right collision
	 //c = -2 -> left collision
	 //c = 0 -> no collision
	 bool collisionWith(ObjectGL* obj, int & c);
	 bool collisionWith(ObjectGL* obj);

	 vector<ObjectGL*>* world;
	 string name;
	 int x,y; //coordinates of the center of the object
	 int x_size; //width/2
	 int y_size; //height/2


};

#endif // OBJECTGL_H
