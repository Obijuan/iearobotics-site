#ifndef SPHERE_H_INCLUDED
#define SPHERE_H_INCLUDED

#include <iostream>
#include "AbstractObject.h"
#include "PrimitiveObject.h"

using namespace std;

class Sphere : public PrimitiveObject
{
public:
    Sphere() : sr(0), faces(50) {}
    Sphere(double sr) : sr(sr), faces(50)
		{debug("Sphere construct!");}

    inline void radius(double sr){this->sr=sr;}
    void num_faces(int faces){this->faces=faces;}
    void gen_scad(int indent=0) const;
    void print_ast(int indent) const;
    Sphere& clone() const;

private:
    double sr;
    int faces;
};


#endif // SPHERE_H_INCLUDED
