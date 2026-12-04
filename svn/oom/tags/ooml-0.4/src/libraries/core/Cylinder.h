#ifndef CYLINDER_H_INCLUDED
#define CYLINDER_H_INCLUDED

#include <iostream>
#include "AbstractObject.h"
#include "PrimitiveObject.h"

using namespace std;

class Cylinder : public PrimitiveObject
{
public:
    Cylinder() : sr1(0), sr2(0), sh(0), faces(50) {}
    Cylinder(double sr1, double sr2, double sh) : sr1(sr1), sr2(sr2), sh(sh), faces(50)
		{debug("Cube construct!");}
    Cylinder(double sr1, double sh) : sr1(sr1), sr2(sr1), sh(sh), faces(50)
      {debug("Cube construct!");}

    void size(double sr1, double sr2, double sh);
    void num_faces(int faces){this->faces=faces;}
    void gen_scad(int indent=0) const;
    void print_ast(int indent) const;
	 virtual Cylinder& clone() const;

private:
    double sr1;
    double sr2;
    double sh;
    int faces;
};


#endif // CUBE_H_INCLUDED
