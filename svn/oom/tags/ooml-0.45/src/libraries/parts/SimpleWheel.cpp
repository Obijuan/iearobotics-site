#include "SimpleWheel.h"

SimpleWheel::~SimpleWheel()
{
    //dtor
}

string SimpleWheel::gen_scad(int indent) const{
    Obj obj = gen_expression();
	 return obj.gen_scad(indent);
}

void SimpleWheel::print_ast(int indent) const{
    cout << "//- ";
    spaces(indent);

    //-- Print the cube's properties
    cout << "WHEEL("<< radius << "," << axe_radius << "," << width  << ")";

    //-- Print the object's properties
    print_properties();
}

SimpleWheel& SimpleWheel::clone() const{
    SimpleWheel* wheel = new SimpleWheel(radius, axe_radius, width);
    wheel->set_dynamic(true);
    return *wheel;
}

Obj SimpleWheel::gen_expression() const{
    Obj axe = Cylinder(axe_radius,width+1);
    Obj wheel = Cylinder(radius,width);
    wheel = wheel - axe;
    return wheel;
}
