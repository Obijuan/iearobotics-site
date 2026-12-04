#include <iostream>
#include "Sphere.h"

using namespace std;

void Sphere::gen_scad(int indent) const
{
    spaces(indent);
    cout << "sphere(" << sr << ", $fn=" << faces <<",center=true);" << endl;
}

void Sphere::print_ast(int indent) const
{
    cout << "//- ";
    spaces(indent);

    //-- Print the cube's properties
    cout << "SPHERE("<< sr << "," << faces << ")";

    //-- Print the object's properties
    print_properties();
}

Sphere& Sphere::clone() const
{

    Sphere* sphere = new Sphere(sr);
    sphere->num_faces(faces);
    sphere->set_dynamic(true);

    return *sphere;
}


