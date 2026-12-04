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

#ifndef ROUNDEDCYLINDER_H
#define ROUNDEDCYLINDER_H

#include "oom.h"

class RoundedCylinder : public PrimitiveObject {
    public:
        RoundedCylinder(double r, double h, double sr);
        RoundedCylinder(double r, double h, double sr, bool up, bool down);

        void setProperties(double r, double h, double sr, bool up, bool down);

        string gen_scad(int indent = 0) const;
        void print_ast(int indent) const;
        RoundedCylinder& clone() const;

    private:
        double _radius;
        double _sr;
        double _high;
        bool _up;
        bool _down;
};

#endif // ROUNDEDCYLINDER_H
