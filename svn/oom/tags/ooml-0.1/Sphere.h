#include "BaseObject.h"
#include "TranslatedObject.h"

#ifndef SPHERE_H_INCLUDED
#define SPHERE_H_INCLUDED

class ClassSphere : public ClassBaseObject
{


public:
    //-- Constructors
    ClassSphere(double sr, double ss) : sr(sr), ss(ss) {}
    ClassSphere() : sr(0), ss(0) {}

    //-- Generate code for openscad
    virtual void gen_scad();

    //-- Debug
    void debug();

private:
    //-- Sphere size
    double sr;
    double ss;

};

typedef ClassSphere& SphereRef;
SphereRef Sphere(double sr, double ss);



#endif // SPHERE_H_INCLUDED
