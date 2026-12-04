#include <iostream>
#include "Sphere.h"
#include "BaseObject.h"
#include "TranslatedObject.h"

using namespace std;


void ClassSphere::gen_scad()
{
    cout << "sphere(r=" << sr << ",center=true, $fn=" << ss << " );" << endl;
}

void ClassSphere::debug()
{
    cout << "Sphere: Debug: Size=(" << sr << ")" << endl;
}

SphereRef Sphere(double sr, double ss)
{
    ClassSphere *c = new ClassSphere(sr, ss);

    return *c;
}
