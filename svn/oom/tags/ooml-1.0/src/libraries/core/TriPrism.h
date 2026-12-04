/**********************************************************************
 *
 * This code is part of the OOML project
 *
 * @author[creator] Ana de Prado
 * @author[creator] Alberto Valero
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

#ifndef TRIPRISM_H
#define TRIPRISM_H

#include <iostream>
#include "PrimitiveObject.h"

class TriPrism : public PrimitiveObject {
    public:
        TriPrism() :
            sx(0),
            sy(0),
            sz(0)
        {
        }
        TriPrism(double sx, double sy, double sz) :
            sx(sx),
            sy(sy),
            sz(sz)
        {
            debug("TriPrism construct!");
        }

        void size(double sx, double sy, double sz);
        string gen_scad(int indent = 0) const;
        void print_ast(int indent) const;
        TriPrism& clone() const;

    private:
        double sx;
        double sy;
        double sz;
};

#endif // TRIPRISM_H
