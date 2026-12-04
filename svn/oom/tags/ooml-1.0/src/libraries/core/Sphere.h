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

#ifndef SPHERE_H_INCLUDED
#define SPHERE_H_INCLUDED

#include <iostream>
#include "AbstractObject.h"
#include "PrimitiveObject.h"

using namespace std;

class Sphere : public PrimitiveObject {
    public:
        Sphere() :
            _sr(0),
            _center(true),
            _faces(50)
        {
        }
        Sphere(double sr, bool center = true) :
            _sr(sr),
            _center(center),
            _faces(50)
        {
            debug("Sphere construct!");
        }

        inline void radius(double sr)
        {
            this->_sr = sr;
        }
        void num_faces(int faces)
        {
            this->_faces = faces;
        }
        inline void set_center(bool center)
        {
            this->_center = center;
        }

        string gen_scad(int indent = 0) const;
        void print_ast(int indent) const;
        Sphere& clone() const;

    private:
        double _sr;
        bool _center;
        int _faces;
};

#endif // SPHERE_H_INCLUDED
