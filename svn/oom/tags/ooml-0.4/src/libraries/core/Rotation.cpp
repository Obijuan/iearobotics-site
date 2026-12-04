#include <iostream>
#include <sstream>
#include "Rotation.h"

using namespace std;

int Rotation::num = 0;

void Rotation::gen_scad(int indent) const
{
    stringstream id;
	 id << "rotate([" << fixed << ax << "," << ay << "," << az << "]) {";
    UniObject::gen_scad(id.str(),indent);
	 cout << endl;
	 spaces(indent);
	 cout << "} //end rotation";

}

void Rotation::print_ast(int indent) const
{
    stringstream id;

    id << "ROTATION(" << fixed << ax << "," << ay << "," << az << ") ";
    UniObject::print_ast(id.str(),indent);
}

Rotation& Rotation::clone() const
{
    debug("Rotation: clone!");
    Rotation* t = new Rotation(ax,ay,az);
    UniObject::clone(t);

    return *t;
}
