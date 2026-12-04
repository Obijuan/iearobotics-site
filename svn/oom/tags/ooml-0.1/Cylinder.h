#include "BaseObject.h"
#include "TranslatedObject.h"

#ifndef CYLINDER_H_INCLUDED
#define CYLINDER_H_INCLUDED

class ClassCylinder : public ClassBaseObject
{


public:
    //-- Constructors
    ClassCylinder(double h, double r1, double r2,double quality) : h(h),r1(r1),r2(r2),quality(quality) {}
		ClassCylinder(double h, double r,double quality) : h(h),r1(r),r2(r),quality(quality) {}
    ClassCylinder() : h(0),r1(0),r2(0),quality(0) {}

    //-- Generate code for openscad
    virtual void gen_scad();

    //-- Debug
    void debug();

private:
    //-- Two bases radius
    double r1;
    double r2;
    //-- Height of the cylinder
		double h;
		//-- Quality of the circunferences
		double	quality;

};

typedef ClassCylinder& CylinderRef;

CylinderRef Cylinder(double h,double r1, double r2,double quality);



#endif // CYLINDER_H_INCLUDED
