/**********************************************************************
 *
 * This code is part of the OOML project
 *
 * @author[creator]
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

#ifndef OOML_VECTOR_H
#define OOML_VECTOR_H

class OOML_Vector {
    public:
        /** Default constructor */
        OOML_Vector();
        /** Constructor with parameters */
        OOML_Vector(float tx, float ty, float tz, float ax, float ay, float az);

        void set_pose(float a, float b, float c); /** Set the parameters of pose depending on the previous pose */
        void set_normal(float a, float b, float c); /** Set the parameters of normal depending on the previous normal */
        void set_value_pose(float a, float b, float c); /** Set the parameters of pose with absolute values */
        void set_value_normal(float a, float b, float c); /** Set the parameters of normal with absolute values */
        float get_pose(int pos);
        float get_normal(int pos);
        OOML_Vector operator =(OOML_Vector);

    private:
        float pose[3]; /** Position of the vector */
        float normal[3]; /** Orientation of the vector */
};

#endif // OOML_VECTOR_H
