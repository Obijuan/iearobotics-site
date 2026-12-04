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

#ifndef Movement_H_INCLUDED
#define Movement_H_INCLUDED

#include <sstream>
#include "AbstractObject.h"
#include "UniObject.h"
#include "OOML_Vector.h"

using namespace std;

/*************************************************************************/
/* Movement class                                                     */
/*-----------------------------------------------------------------------*/
/* These represent UniObjects that contain the object to be translated   */
/* It is an internal class and should NOT be used directly by the users  */
/*************************************************************************/
class Movement : public UniObject {
    public:
        Movement(OOML_Vector a, OOML_Vector b) :
            i_tx(a.get_pose(0)),
            i_ty(a.get_pose(1)),
            i_tz(a.get_pose(2)),
            i_ax(a.get_normal(0)),
            i_ay(a.get_normal(1)),
            i_az(a.get_normal(2)),
            f_tx(b.get_pose(0)),
            f_ty(b.get_pose(1)),
            f_tz(b.get_pose(2)),
            f_ax(b.get_normal(0)),
            f_ay(b.get_normal(1)),
            f_az(b.get_normal(2))
        {
            id = num;
            ++num;
            stringstream s;
            s << "Movement CONSTRUCTOR! (" << id << ")";
            debug(s.str());
            stimate_angles();
            if (i_ax == 0 && i_ay == 0 && i_az == 0)
                i_az = 1;
            if (f_ax == 0 && f_ay == 0 && f_az == 0)
                f_az = 1;
        }

        Movement(double a_tx,
                 double a_ty,
                 double a_tz,
                 double a_ax,
                 double a_ay,
                 double a_az,
                 double b_tx,
                 double b_ty,
                 double b_tz,
                 double b_ax,
                 double b_ay,
                 double b_az) :
            i_tx(a_tx),
            i_ty(a_ty),
            i_tz(a_tz),
            i_ax(a_ax),
            i_ay(a_ay),
            i_az(a_az),
            f_tx(b_tx),
            f_ty(b_ty),
            f_tz(b_tz),
            f_ax(b_ax),
            f_ay(b_ay),
            f_az(b_az)
        {
            id = num;
            ++num;
            stringstream s;
            s << "Movement CONSTRUCTOR! (" << id << ")";
            debug(s.str());
            stimate_angles();
            if (i_ax == 0 && i_ay == 0 && i_az == 0)
                i_az = 1;
            if (f_ax == 0 && f_ay == 0 && f_az == 0)
                f_az = 1;
        }

        ~Movement()
        {
            stringstream s;
            s << "//Movement DESTRUCTOR! (" << id << ")";
            debug(s.str());
        }

        string gen_scad(int indent) const;
        void print_ast(int indent) const;
        Movement& clone() const;
        void stimate_angles();

        static int num;

    private:
        double i_tx, i_ty, i_tz, i_ax, i_ay, i_az;
        double f_tx, f_ty, f_tz, f_ax, f_ay, f_az;
        double i_alpha, i_beta, f_alpha, f_beta;
        int id;
};

#endif // Movement_H_INCLUDED
