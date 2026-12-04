/**********************************************************************
 *
 * This code is part of the OOML project
 *
 * @author[creator] Rodrigo Azofra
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
#include "Cross.h"

using namespace std;

Cross::Cross(double lng, double wdth, double thcknss, double pstn, bool center)
{
    if (pstn > lng)
        pstn = lng;

    _lng = sqrt(lng * lng);
    _wdth = sqrt(wdth * wdth);
    _thcknss = sqrt(thcknss * thcknss);
    _pstn = sqrt(pstn * pstn);
    _center = center;

    debug("Cross construct!");
}

string Cross::gen_scad(int indent) const
{
    stringstream out;
    cout << spaces(indent);

    out << "//Cross code:" << endl;
    out << "union(){" << endl;
    out << "	translate([0,"
        << (-_thcknss / 2)
        << ","
        << (-_thcknss / 2)
        << "])"
        << endl;

    out << "		cube(["
        << _lng
        << ","
        << _thcknss
        << ","
        << _thcknss
        << " ], center="
        << (_center ? "true" : "false")
        << ");"
        << endl;

    out << "	translate(["
        << _pstn
        << ","
        << (-_wdth / 2)
        << ","
        << (-_thcknss / 2)
        << " ])"
        << endl;

    out << "		cube(["
        << _thcknss
        << ","
        << _wdth
        << ","
        << _thcknss
        << "], center="
        << (_center ? "true" : "false")
        << ");"
        << endl;
    out << "}" << endl;
    out << "//End code." << endl;

    return out.str();
}

void Cross::print_ast(int indent) const
{
    cout << "//- ";
    cout << spaces(indent);

    //-- Print the cube's properties
    cout << "Cross("
         << _lng
         << ","
         << _wdth
         << ","
         << _thcknss
         << ","
         << _pstn
         << ","
         << (_center ? "true" : "false")
         << ")";

    //-- Print the object's properties
    print_properties();
}

Cross& Cross::clone() const
{
    Cross* cross = new Cross(_lng, _wdth, _thcknss, _pstn, _center);
    cross->set_dynamic(true);

    return *cross;
}
