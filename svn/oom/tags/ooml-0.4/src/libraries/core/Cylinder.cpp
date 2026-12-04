#include <iostream>
#include "Cylinder.h"

using namespace std;

void Cylinder::size(double sr1, double sr2, double sh)
{
    this->sr1=sr1;
    this->sr2=sr2;
    this->sh=sh;
}


void Cylinder::gen_scad(int indent) const
{
    spaces(indent);
    cout << "cylinder(h=" << sh <<", r1=" << sr1 <<", r2=" << sr2 << ", $fn=" << faces <<",center=true);" << endl;
}

void Cylinder::print_ast(int indent) const
{
    cout << "//- ";
    spaces(indent);

    //-- Print the cube's properties
    cout << "CYLINDER("<< sh << "," << sr1 << "," << sr2 << "," << faces << ")";

    //-- Print the object's properties
    print_properties();
}

Cylinder& Cylinder::clone() const
{
    //cout << "//Cube clone!" << endl;

    Cylinder* cylinder = new Cylinder(this->sr1,this->sr2, this->sh);
    cylinder->num_faces(faces);
    cylinder->set_dynamic(true);

    return *cylinder;
}
