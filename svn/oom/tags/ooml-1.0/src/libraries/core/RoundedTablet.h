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

#ifndef ROUNDEDTABLET_H
#define ROUNDEDTABLET_H

#include "oom.h"

class RoundedTablet : public PrimitiveObject {
    public:
        RoundedTablet(double x,
                      double y,
                      double z,
                      double r,
                      bool one = true,
                      bool two = true,
                      bool three = true,
                      bool four = true);

        string gen_scad(int indent = 0) const;
        void print_ast(int indent) const;
        RoundedTablet& clone() const;

        static int num;

    private:
        double x_side; //!< The value of the x side
        double y_side; //!< The value of the y side
        double z_side; //!< The value of the z side
        double r_round; //!< The rounding radius
        bool one, two, three, four; //!< Corners to be rounded
};

#endif // RoundedTablet_H
