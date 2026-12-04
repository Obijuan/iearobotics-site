/**********************************************************************
 *
 * This code is part of the OOML project
 *
 * @author[creator] Rodrigo Azofra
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

#ifndef LINK_H_INCLUDED
#define LINK_H_INCLUDED

#include <iostream>
#include <math.h>
#include "../core/AbstractObject.h"
#include "../core/PrimitiveObject.h"

using namespace std;

class Link : public PrimitiveObject {
    public:
        Link() :
            lng(0),
            wdth(0),
            r1(0),
            r2(0),
            parallel(true)
        {
        }

        Link(double _lng, double _wdth, double _r1, double _r2, bool _parallel);

        string gen_scad(int indent = 0) const;

        void print_ast(int indent) const;

        Link& clone() const;

    private:
        double lng;
        double wdth;
        double r1;
        double r2;
        bool parallel;
};

#endif // CROSS_H_INCLUDED
