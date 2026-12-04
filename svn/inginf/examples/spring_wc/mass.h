#ifndef MASS_H
#define MASS_H

#include "drawableoject.h"

namespace Gnuplot{
	 class GnuplotGui;
}

class Mass : public DrawableObject
{
public:
	 Mass(Gnuplot::GnuplotGui* gui):DrawableObject(gui){}
	 void drawGnuplot();

	 double m;  //mass
	 double x;  //position
	 double v; //speed
	 double a; //acceleration

	 double nextPosition(double f, double At, double &v=0, double &a=0);
};

#endif // MASS_H
