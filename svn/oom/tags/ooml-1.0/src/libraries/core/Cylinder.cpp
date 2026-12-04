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
#include "Cylinder.h"

using namespace std;

void Cylinder::size(double sh, double sr1, double sr2)
{
    this->_sh = sh;
    this->_sr1 = sr1;
    this->_sr2 = sr2;
}

string Cylinder::gen_scad(int indent) const
{
    stringstream out;
    out << spaces(indent);
    out << "cylinder(h="
        << _sh
        << ", r1="
        << _sr1
        << ", r2="
        << _sr2
        << ", $fn="
        << _faces
        << ", center="
        << (_center ? "true" : "false")
        << ");"
        << endl;
    return out.str();
}

void Cylinder::print_ast(int indent) const
{
    cout << "//- ";
    spaces(indent);

    //-- Print the cube's properties
    cout << "CYLINDER("
         << _sh
         << ","
         << _sr1
         << ","
         << _sr2
         << ","
         << (_center ? "true" : "false")
         << ","
         << _faces
         << ")";

    //-- Print the object's properties
    print_properties();
}

Cylinder& Cylinder::clone() const
{
    //cout << "//Cube clone!" << endl;

    Cylinder* cylinder = new Cylinder(this->_sh, this->_sr1, this->_sr2, this->_center);
    cylinder->num_faces(_faces);
    cylinder->set_dynamic(true);

    return *cylinder;
}
