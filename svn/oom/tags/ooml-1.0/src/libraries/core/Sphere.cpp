/**********************************************************************
 *
 * This code is part of the OOML project
 *
 * @author[creator] Juan Gonzalez-Gomez
 * @author[creator] Alberto Valero-Gomez
 * @author[collaborator] Raul Perula
 *
 * OOML is licensed under the Common Creative License,
 * Attribution-ShareAlike 3.0
 *
 * You are free:
 *   - to Share - to copy, distribute and transmit the work
 *   - to Remix - to adapt the work
 *
 * Under the following conditions:
 *   - Attribution. You must attribute the work in the manner specified
 *     by the author or licenser (but not in any way that suggests that
 *     they endorse you or your use of the work).
 *   - Share Alike. If you alter, transform, or build upon this work,
 *     you may distribute the resulting work only under the same or
 *     similar license to this one.
 *
 * Any of the above conditions can be waived if you get permission
 * from the copyright holder.  Nothing in this license impairs or
 * restricts the author's moral rights.
 *
 * It is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied
 * warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR
 * PURPOSE.
 **********************************************************************/

#include <iostream>
#include "Sphere.h"

using namespace std;

string Sphere::gen_scad(int indent) const
{
    stringstream out;
    out << spaces(indent);
    out << "sphere("
        << _sr
        << ", $fn="
        << _faces
        << ", center="
        << (_center ? "true" : "false")
        << ");"
        << endl;
    return out.str();
}

void Sphere::print_ast(int indent) const
{
    cout << "//- ";
    spaces(indent);

    //-- Print the cube's properties
    cout << "SPHERE(" << _sr << "," << _center << "," << _faces << ")";

    //-- Print the object's properties
    print_properties();
}

Sphere& Sphere::clone() const
{
    Sphere* sphere = new Sphere(_sr);
    sphere->num_faces(_faces);
    sphere->set_dynamic(true);

    return *sphere;
}
