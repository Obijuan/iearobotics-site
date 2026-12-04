/**********************************************************************
 *
 * This code is part of the OOML project
 *
 * @author[creator] Juan Gonzalez-Gomez
 * @author[creator] Alberto Valero-Gomez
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
#include <sstream>
#include "Rotation.h"

using namespace std;

int Rotation::num = 0;

string Rotation::gen_scad(int indent) const
{
    stringstream out;
    stringstream id;

    int a = 0;
    if (tx == 0 && ty == 0 && tz == 0)
        a = 0;
    else
        a = 1;

    if (a == 0)
        id << "rotate([" << fixed << ax << "," << ay << "," << az << "]) {";
    else
        id << "translate(["
           << tx
           << ","
           << ty
           << ","
           << tz
           << "]) {"
           << endl
           << "rotate(["
           << fixed
           << ax
           << ","
           << ay
           << ","
           << az
           << "]){"
           << endl
           << "translate(["
           << -tx
           << ","
           << -ty
           << ","
           << -tz
           << "]) {"
           << endl;

    out << UniObject::gen_scad(id.str(), indent);
    out << endl;
    out << spaces(indent);

    if (a == 1) {
        out << "} //end translation";
        out << endl;
    }

    out << "} //end rotation";
    out << endl;

    if (a == 1) {
        out << "} //end translation";
        out << endl;
    }

    return out.str();
}

void Rotation::print_ast(int indent) const
{
    stringstream id;

    id << "ROTATION("
       << fixed
       << ax
       << ","
       << ay
       << ","
       << az
       << ","
       << tx
       << ","
       << ty
       << ","
       << tz
       << ") ";

    UniObject::print_ast(id.str(), indent);
}

Rotation& Rotation::clone() const
{
    debug("Rotation: clone!");
    Rotation* t = new Rotation(ax, ay, az, tx, ty, tz);
    UniObject::clone(t);

    return *t;
}
