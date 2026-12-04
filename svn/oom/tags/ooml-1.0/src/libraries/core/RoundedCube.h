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

#ifndef ROUNDEDCUBE_H
#define ROUNDEDCUBE_H

#include "../core.h"

class RoundedCube : public PrimitiveObject {
    public:
        RoundedCube(double x,
                    double y,
                    double z,
                    double r,
                    bool one = true,
                    bool two = true,
                    bool three = true,
                    bool four = true);

        string gen_scad(int indent = 0) const;
        void print_ast(int indent) const;
        RoundedCube& clone() const;

        static int num;

    private:
        double _x_side; //!< The value of the x side
        double _y_side; //!< The value of the y side
        double _z_side; //!< The value of the z side
        double _r_round; //!< The rounding radius
        bool _one, _two, _three, _four; //!< Corners to be rounded
};

#endif // ROUNDEDCUBE_H
