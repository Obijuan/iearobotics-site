#ifndef SPRING_H
#define SPRING_H

#include "drawableoject.h"

class Spring : public DrawableObject
{
public:
	 Spring(Gnuplot::GnuplotGui* gui):DrawableObject(gui){}
	 void drawGnuplot();

	 double k; //spring constant
	 double l0; //spring nautral length
	 double x0; //spring init position
	 double l; //spring current length

	 double force(){
		  return ((l0-l)*k);
	 }
};

#endif // SPRING_H
