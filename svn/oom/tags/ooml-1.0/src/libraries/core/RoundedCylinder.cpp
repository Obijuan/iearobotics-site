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

#include "RoundedCylinder.h"

RoundedCylinder::RoundedCylinder(double r, double h, double sr)
{
    setProperties(r, h, sr, true, true);
}

RoundedCylinder::RoundedCylinder(double r,
                                 double h,
                                 double sr,
                                 bool up,
                                 bool down)
{
    setProperties(r, h, sr, up, down);
}

void RoundedCylinder::print_ast(int indent) const
{
    cout << "RoundedCylinder("
         << _radius
         << ","
         << _high
         << ","
         << _sr
         << ","
         << _up
         << ","
         << _down
         << ") ";

    //-- Print the object's properties
    print_properties();
}

void RoundedCylinder::setProperties(double r,
                                    double h,
                                    double sr,
                                    bool up,
                                    bool down)
{
    _radius = r;
    _high = h;

    if (sr > h / 2) {
        _sr = h / 2;
    }
    else {
        _sr = sr;
    }

    if (sr > r / 2) {
        _sr = r / 2;
    }
    else {
        _sr = sr;
    }

    _up = up;
    _down = down;
}

RoundedCylinder& RoundedCylinder::clone() const
{
    debug("RoundedCylinder: clone!");
    RoundedCylinder* rc = new RoundedCylinder(_radius, _high, _sr, _up, _down);
    rc->set_dynamic(true);

    return *rc;
}

string RoundedCylinder::gen_scad(int indent) const
{
    Cylinder c_in(_high, _radius - _sr);
    Cylinder c_out(_high - 2 * _sr, _radius);
    Obj rc = c_in + c_out;

    if (_up) {
        Toroid tup(_radius - _sr, _sr, 100);
        Obj t_up = tup.translate(0, 0, _high / 2 - _sr);
        rc += t_up;
    }
    else {
        Cylinder c1(2 * _sr, _radius);
        Obj cc1 = c1.translate(0, 0, _high / 2 - _sr);
        rc += cc1;
    }

    if (_down) {
        Toroid tdown(_radius - _sr, _sr, 100);
        Obj t_down = tdown.translate(0, 0, -_high / 2 + _sr);
        rc += t_down;
    }
    else {
        Cylinder c2(2 * _sr, _radius);
        Obj cc2 = c2.translate(0, 0, -_high / 2 + _sr);
        rc += cc2;
    }

    return rc.gen_scad(0);
}
