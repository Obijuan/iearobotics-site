//	Class wheel: it defines a wheel
//	A basic wheel is defined by the difference of two cylinders
//	One cylinder is the body of the wheel
//	The other cylinder creates the axis hole for the wheel

#include "Wheel.h"

using namespace std;


void ClassWheel::debug()
{
  
} 

WheelRef Wheel(double wr, double ar, double w,double quality)
{
    ClassWheel *c = new ClassWheel(wr,ar,w,quality);

    return *c;
}

