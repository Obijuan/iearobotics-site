#ifndef DRAWABLEOJECT_H
#define DRAWABLEOJECT_H

namespace Gnuplot{
	 class GnuplotGui;
}

class DrawableObject
{
public:
	 DrawableObject(Gnuplot::GnuplotGui* gui):gui(gui){}
	 virtual void drawGnuplot() = 0;
	 virtual double getX0(){return x0};
	 virtual double getXf(){return xf};
	 virtual double setX0(double x){x0=x};
	 virtual double setXf(double x){xf=x};

	 double x0,xf;

protected:
	 Gnuplot::GnuplotGui* gui;
};

#endif // DRAWABLEOJECT_H
