/**********************************************************************
 *
 * This code is part of the OOML project
 *
 * @author[creator]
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

#include "OOML_Vector.h"

OOML_Vector::OOML_Vector()
{
    set_value_pose(0, 0, 0);
    set_value_normal(0, 0, 0);
}

OOML_Vector::OOML_Vector(float tx,
                         float ty,
                         float tz,
                         float ax,
                         float ay,
                         float az)
{
    set_value_pose(tx, ty, tz);
    set_value_normal(ax, ay, az);
}

void OOML_Vector::set_pose(float a, float b, float c)
{
    pose[0] = +a;
    pose[1] = +b;
    pose[2] = +c;
}

void OOML_Vector::set_value_pose(float a, float b, float c)
{
    pose[0] = a;
    pose[1] = b;
    pose[2] = c;
}

void OOML_Vector::set_normal(float a, float b, float c)
{
    normal[0] = +a;
    normal[1] = +b;
    normal[2] = +c;
}

void OOML_Vector::set_value_normal(float a, float b, float c)
{
    normal[0] = a;
    normal[1] = b;
    normal[2] = c;
}

float OOML_Vector::get_normal(int pos)
{
    if (pos > 2)
        pos = 2;
    if (pos < 0)
        pos = 0;

    return normal[pos];
}

float OOML_Vector::get_pose(int pos)
{
    if (pos > 2)
        pos = 2;
    if (pos < 0)
        pos = 0;

    return pose[pos];
}

OOML_Vector OOML_Vector::operator =(OOML_Vector a)
{
    OOML_Vector b(a.get_pose(0), a.get_pose(1), a.get_pose(2), a.get_normal(0), a.get_normal(1), a.get_normal(2));
    return b;
}
