#include "Color.h"

#include <iostream>
#include <sstream>


using namespace std;

int Color::num = 0;

void Color::gen_scad(int indent) const
{
	 stringstream id;
	 id << "color([" << fixed << r << "," << g << "," << b << "]) {";
	 UniObject::gen_scad(id.str(),indent);
	 cout << endl;
	 spaces(indent);
	 cout << "} //end color" << endl;
}

void Color::print_ast(int indent) const
{
	 stringstream id;

	 id << "Color(" << fixed << r << "," << g << "," << b << ") ";
	 UniObject::print_ast(id.str(),indent);
}

Color& Color::clone() const
{
	 debug("Color: clone!");
	 Color* t = new Color(r,g,b);
	 UniObject::clone(t);

	 return *t;
}
