#include "vector2d.h"
#include <iostream>

using namespace std;

CartesianVector operator+(CartesianVector v1, CartesianVector v2){
	 CartesianVector vsuma;
	 vsuma.x = v1.x + v2.x;
	 vsuma.y = v1.y + v2.y;

	 return vsuma;
}

double operator*(CartesianVector v1, CartesianVector v2){
	 double producto;
	 producto = v1.x * v2.x + v1.y * v2.y;

	 return producto;
}


int main(void){
	 PolarVector vector1;
	 vector1.setArg(45);
	 vector1.setMod(10);

	 double x,y;
	 vector1.toCartesianCoords(x,y);

	 cout << "x= " << x << ", y= " << y << endl;


	 CartesianVector vector2(4,90);
	 CartesianVector vector3(2,3);
	 CartesianVector vector_suma;
	 vector_suma = vector2 + vector3; // suma =( x2+x3), (y2+y3)

	 cout << "suma: x= " << vector_suma.x << ",y = " << vector_suma.y << endl;

	 double producto_escalar;
	 producto_escalar = vector2 * vector3; //producto escalar = x2*x3 + y2*y3

	 cout << "producto escalar: " << producto_escalar << endl;

	 Vector2D* vector4;
	 vector4 = new CartesianVector(10,20);
	 double module = vector4->mod();
	 double argument = vector4->arg();
	 delete vector4;

	 cout << "module: "<< module << endl;
	 cout << "argument: "<< argument << endl;

	 CartesianVector vector5(10,5);
	 double r,t;
	 vector5.toPolarCoords(r,t);

	 cout << "Polar coords: r= " << r << ", theta= " << t << endl;
	 return 0;
}

