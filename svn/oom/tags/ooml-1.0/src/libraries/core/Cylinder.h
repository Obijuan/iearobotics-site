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

#ifndef CYLINDER_H_INCLUDED
#define CYLINDER_H_INCLUDED

#include <iostream>
#include "AbstractObject.h"
#include "PrimitiveObject.h"

using namespace std;

class Cylinder : public PrimitiveObject {
    public:
        // Empty Constructor
        Cylinder() :
            _sr1(0),
            _sr2(0),
            _sh(0),
            _center(true),
            _faces(50)
        {
        }

        // Parametrized Constructor
        Cylinder(double sh, double sr1, bool center = true) :
            _sr1(sr1),
            _sr2(sr1),
            _sh(sh),
            _center(center),
            _faces(50)
        {
            debug("Cylinder construct!");
        }

        // Parametrized Constructor
        Cylinder(double sh, double sr1, double sr2, bool center = true) :
            _sr1(sr1),
            _sr2(sr2),
            _sh(sh),
            _center(center),
            _faces(50)
        {
            debug("Cylinder construct!");
        }

        // Destructor
        ~Cylinder()
        {
        }

        inline void num_faces(int faces)
        {
            this->_faces = faces;
        }

        inline void set_center(bool center)
        {
            this->_center = center;
        }

        inline void set_r1(double sr1)
        {
            this->_sr1 = sr1;
        }

        inline void set_r2(double sr2)
        {
            this->_sr2 = sr2;
        }

        inline void set_sh(double sh)
        {
            this->_sh = sh;
        }

        inline bool get_center()
        {
            return this->_center;
        }

        inline double get_r1()
        {
            return this->_sr1;
        }

        inline double get_r2()
        {
            return this->_sr2;
        }

        inline double get_sh()
        {
            return this->_sh;
        }

        void size(double sr1, double sr2, double sh);
        string gen_scad(int indent = 0) const;
        void print_ast(int indent) const;
        virtual Cylinder& clone() const;

    private:
        double _sr1;
        double _sr2;
        double _sh;

        bool _center;

        int _faces;
};

#endif // CUBE_H_INCLUDED
