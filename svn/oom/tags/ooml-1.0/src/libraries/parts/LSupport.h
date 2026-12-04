/**********************************************************************
 *
 * This code is part of the OOML project
 *
 * @author[creator] Raúl Pérula Martínez
 * @date Nov 19, 2011
 *
 * @license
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

#ifndef OOM_LSUPPORT_H
#define OOM_LSUPPORT_H

#include "../core/oom.h"
#include "../core/PrimitivePart.h"

class LSupport : public PrimitivePart {
    public:
        /**
         * Parametrized constructor
         */
        LSupport(double heightV,
                 double heightH,
                 double width = 10,
                 double depth = 5,
                 int num_holes = 2,
                 bool support = false) :
            _heightV(heightV),
            _heightH(heightH),
            _width(width),
            _depth(depth),
            _num_holes(num_holes),
            _support(support),
            _radiusV(1),
            _radiusH(1)
        {
        }
        /**
         * Destructor
         */
        virtual ~LSupport()
        {
        }

        /**
         * Public methods
         */
        virtual string gen_scad(int indent = 0) const;
        virtual void print_ast(int indent) const;
        LSupport& clone() const;

    protected:
        double _heightV;
        double _heightH;
        double _width;
        double _depth;

        int _num_holes;

        bool _support;

    private:
        virtual Obj gen_expression() const;

        double _radiusV;
        double _radiusH;
};

#endif
