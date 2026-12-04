#include "vector2d.h"
#include <math.h>

using namespace std;


Vector2D::Vector2D()
{
}

PolarVector::PolarVector(double r, double arg){
	 this->r=r;
	 this->theta=arg;
}

double PolarVector::mod(){
	 return r;
}

double PolarVector::arg(){
	 return theta;
}

void PolarVector::toCartesianCoords(double & x, double & y){
	 x=r*sin(theta*M_PI/180.);
	 y=r*cos(theta*M_PI/180.);
}

void PolarVector::setArg(double arg){
	 this->theta=arg;
}

void PolarVector::setMod(double mod){
	 this->r=mod;
}

CartesianVector::CartesianVector(double x, double y){
	 this->x=x;
	 this->y=y;
}

double CartesianVector::mod(){
	 return (sqrt(x*x +y*y));
}

double CartesianVector::arg(){
	 return (atan(y/x));
}

void CartesianVector::toPolarCoords(double & r, double & theta){
	 r = mod();
	 theta = arg();
}

void CartesianVector::setX(double x){
	 this->x=x;
}

void CartesianVector::setY(double y){
	 this->y=y;
}
