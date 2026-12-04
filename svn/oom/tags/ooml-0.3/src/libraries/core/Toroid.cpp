#include <iostream>
#include "Toroid.h"

using namespace std;

void Toroid::gen_scad(int indent) const
{
    spaces(indent);
    cout << "rotate_extrude(convexity=10, $fn=" << quality << ")" << endl;
    cout << "    translate([" << in_r << ", 0, 0])" << endl;
    cout << "           circle(" << sec_r << ", $fn=" << quality<<");";
}

void Toroid::print_ast(int indent) const
{
    cout << "//- ";
    spaces(indent);

    //-- Print the Toroid's properties
    cout << "TOROID("<< in_r << "," << sec_r << "," << quality << ")";

    //-- Print the object's properties
    print_properties();

}

Toroid& Toroid::clone() const
{
    Toroid* toroid = new Toroid(in_r,sec_r,quality);
    toroid->set_dynamic(true);

    return *toroid;
}
