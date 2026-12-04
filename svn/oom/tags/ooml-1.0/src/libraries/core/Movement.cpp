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
#include "Movement.h"
#include <math.h>

using namespace std;

int Movement::num = 0;

string Movement::gen_scad(int indent) const
{
    stringstream out;
    stringstream id;

    id << "translate(["
       << f_tx
       << ","
       << f_ty
       << ","
       << f_tz
       << "]) {"
       << endl
       << "rotate(["
       << fixed
       << f_alpha
       << ","
       << 0
       << ","
       << f_beta
       << "]){"
       << endl
       << "rotate(["
       << fixed
       << i_alpha
       << ","
       << 0
       << ","
       << 0
       << "]){"
       << endl
       << "rotate(["
       << fixed
       << 0
       << ","
       << 0
       << ","
       << i_beta
       << "]){"
       << endl
       << "translate(["
       << -i_tx
       << ","
       << -i_ty
       << ","
       << -i_tz
       << "]) {"
       << endl;

    out << UniObject::gen_scad(id.str(), indent);
    out << endl;
    out << spaces(indent);

    out << "} //end translation" << endl;
    out << "} //end rotation" << endl;
    out << "} //end rotation" << endl;
    out << "} //end rotation" << endl;
    out << "} //end translation" << endl;

    return out.str();
}

void Movement::print_ast(int indent) const
{
    stringstream id;
    id << "Movement("
       << fixed
       << i_tx
       << ","
       << i_ty
       << ","
       << i_tz
       << ","
       << i_ax
       << ","
       << i_ay
       << ","
       << i_az
       << ","
       << f_tx
       << ","
       << f_ty
       << ","
       << f_tz
       << ","
       << f_ax
       << ","
       << f_ay
       << ","
       << f_az
       << ") ";

    UniObject::print_ast(id.str(), indent);
}

Movement& Movement::clone() const
{
    debug("Movement: clone!");
    Movement* t = new Movement(i_tx, i_ty, i_tz, i_ax, i_ay, i_az, f_tx, f_ty, f_tz, f_ax, f_ay, f_az);
    UniObject::clone(t);

    return *t;
}

void Movement::stimate_angles()
{
    float PI = 3.141592654;

    float ax_i, az_i;
    az_i = atan(i_ax / i_ay);
    ax_i = atan(i_ay / i_az);

    if (az_i < 0)
        az_i = -az_i;
    if (ax_i < 0)
        ax_i = -ax_i;

    if (i_ay < 0 && i_az > 0)
        ax_i = -ax_i;

    if (i_ay < 0 && i_az < 0)
        ax_i = -PI + ax_i;

    if (i_ay > 0 && i_az < 0)
        ax_i = PI - ax_i;

    if (i_ax > 0 && i_ay < 0)
        az_i = -az_i;

    if (i_ax < 0 && i_ay > 0)
        az_i = -az_i;

    if (i_ay == 0 && i_ax != 0) {
        az_i = PI / 2;
        ax_i = atan(i_ax / i_az);

        if (ax_i < 0)
            ax_i = -ax_i;

        if (i_az < 0)
            ax_i = PI - ax_i;

        if (i_ax < 0)
            ax_i = -ax_i;
    }

    if (i_ay == 0 && i_ax == 0) {
        az_i = 0;
        if (i_az < 0)
            ax_i = PI;
    }

    float ax_f, az_f;
    ax_f = atan(f_ay / f_az);
    az_f = atan(f_ay / f_ax);

    if (ax_f < 0)
        ax_f = -ax_f;
    if (az_f < 0)
        az_f = -az_f;

    if (f_ay < 0 && f_az < 0)
        ax_f = PI - ax_f;

    if (f_ay > 0 && f_az < 0)
        ax_f = PI - ax_f;

    if (f_ax < 0 && f_ay > 0)
        az_f = -PI + az_f;

    if (f_ax < 0 && f_ay < 0)
        az_f = -az_f;

    if (f_ax > 0 && f_ay > 0)
        az_f = PI - az_f;

    if (f_ax == 0 && f_ay < 0)
        az_f = 0;

    if (f_ax == 0 && f_ay > 0)
        az_f = PI;

    if (f_ay == 0 && f_ax != 0) {
        az_f = 0;
        ax_f = atan(f_ax / f_az);

        if (ax_f < 0)
            ax_f = -ax_f;

        if (f_az < 0)
            ax_f = PI - ax_f;

        if (f_ax > 0)
            az_f = PI / 2;
        if (f_ax < 0)
            az_f = -PI / 2;
    }

    if (f_ay == 0 && f_ax == 0) {
        az_f = 0;
        if (f_az < 0)
            ax_f = PI;
    }

    i_alpha = (180 / PI) * ax_i;
    i_beta = (180 / PI) * az_i;
    f_alpha = (180 / PI) * ax_f;
    f_beta = (180 / PI) * az_f;
}
