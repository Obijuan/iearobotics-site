#include <iostream>
#include "Cylinder.h"
#include "BaseObject.h"
#include "TranslatedObject.h"

using namespace std;


void ClassCylinder::gen_scad()
{
    cout << "cylinder(h=" << h << ",r1=" << r1 << ",r2=" << r2 <<",$fn=" << quality << ",center=true);" << endl;
}

void ClassCylinder::debug()
{
    cout << "Cylinder: Debug: Size=(h=" << h << ",r1=" << r1 << ",r2= "
         << r2 << " ,$fn="<< quality << ")" << endl;
}

CylinderRef Cylinder(double h,double r1, double r2, double quality)
{
    ClassCylinder *c = new ClassCylinder(h,r1,r2,quality);

    return *c;
}
