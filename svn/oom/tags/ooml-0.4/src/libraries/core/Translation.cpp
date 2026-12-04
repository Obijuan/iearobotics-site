#include <iostream>
#include <sstream>
#include "Translation.h"

using namespace std;

int Translation::num = 0;

void Translation::gen_scad(int indent) const
{
    stringstream id;
	 id << "translate([" << fixed << tx << "," << ty << "," << tz << "]){ ";
    UniObject::gen_scad(id.str(),indent);

	 cout << endl;
	 spaces(indent);
	 cout << "} //end translation" << endl;
}

void Translation::print_ast(int indent) const
{
    stringstream id;
    id << "TRANSLATION(" << fixed << tx << ","  << ty << ","  << tz << ") ";
    UniObject::print_ast(id.str(),indent);
}

Translation& Translation::clone() const
{
    debug("Translation: clone!");
    Translation* t = new Translation(tx,ty,tz);
    UniObject::clone(t);

    return *t;
}
