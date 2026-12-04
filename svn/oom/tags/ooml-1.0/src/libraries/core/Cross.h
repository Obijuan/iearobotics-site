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

#ifndef CROSS_H_INCLUDED
#define CROSS_H_INCLUDED

#include <iostream>
#include <math.h>
#include "AbstractObject.h"
#include "PrimitiveObject.h"

using namespace std;

class Cross : public PrimitiveObject {
    public:
        Cross() :
            _lng(0),
            _wdth(0),
            _thcknss(0),
            _pstn(0),
            _center(false)
        {
        }

        Cross(double lng,
              double wdth,
              double thcknss,
              double pstn,
              bool center = false);

        inline void set_center(bool center)
        {
            this->_center = center;
        }

        string gen_scad(int indent = 0) const;
        void print_ast(int indent) const;
        Cross& clone() const;

    private:
        //Cross is symmetric
        double _lng;
        double _wdth;
        double _thcknss;
        double _pstn;
        bool _center;
};

#endif // CROSS_H_INCLUDED
