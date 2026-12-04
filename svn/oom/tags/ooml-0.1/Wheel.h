//	Class wheel: it defines a wheel
//	A basic wheel is defined by the difference of two cylinders
//	One cylinder is the body of the wheel
//	The other cylinder creates the axis hole for the wheel



#ifndef WHEEL_H_INCLUDED
#define WHEEL_H_INCLUDED

#include "Cylinder.h"
#include "DifferenceObject.h"

class	ClassWheel : public ClassBaseObject
{
	public:
		 //-- Constructors
    ClassWheel(double wr, double ar, double w,double quality):wheel(0){
			ClassBaseObject* ext_cil = new ClassCylinder(w,wr,quality);
			ClassBaseObject* int_cil = new ClassCylinder(1.1*w,ar,quality);
			wheel = &((*ext_cil) - (*int_cil));
		//	(*ext_cil - *int_cil);
		}

		~ClassWheel(){ delete wheel; }
	
    //-- Generate code for openscad
    virtual void gen_scad(){wheel->gen_scad();};

    //-- Debug
    void debug();

	private:

		ClassBaseObject* wheel;
		// Variables to build the wheel
		
};

typedef ClassWheel& WheelRef;
WheelRef Wheel(double wr, double ar, double w,double quality);

#endif // WHEEL_H_INCLUDED
