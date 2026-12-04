#include <iostream>
#include "Cube.h"

using namespace std;

void Cube::size(double sx, double sy, double sz)
{
    this->sx=sx;
    this->sy=sy;
    this->sz=sz;
}

void Cube::gen_scad(int indent) const
{
    spaces(indent);
    cout << "cube([" << sx << "," << sy << "," << sz <<"],center=true);" << endl;
}

void Cube::print_ast(int indent) const
{
    cout << "//- ";
    spaces(indent);

    //-- Print the cube's properties
    cout << "CUBE("<< sx << "," << sy << "," << sz << ")";

    //-- Print the object's properties
    print_properties();

}

Cube& Cube::clone() const
{
    Cube* cube = new Cube(this->sx,this->sy, this->sz);
    cube->set_dynamic(true);

    return *cube;
}
