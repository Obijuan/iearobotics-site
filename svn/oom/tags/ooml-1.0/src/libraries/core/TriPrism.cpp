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

#include <iostream>
#include "TriPrism.h"

using namespace std;

// Para escalar el prisma y que ocupe eso en los ejes X,Y,Z
void TriPrism::size(double sx, double sy, double sz)
{
    this->sx = sx;
    this->sy = sy;
    this->sz = sz;
}

// Para generar el códico de OpenSCAD
string TriPrism::gen_scad(int indent) const
{
    stringstream out;
    out << spaces(indent);

    out << "// TriPrism!! :D" << endl << endl;
    out << "polyhedron ( points = [[0,0,"
        << sz
        << "], ["
        << sx
        << ",0,"
        << sz
        << "], ["
        << sx
        << ","
        << -sy / 2
        << ",0], [0,"
        << -sy / 2
        << ",0], [0,"
        << sy / 2
        << ",0], ["
        << sx
        << ","
        << sy / 2
        << ",0], ], "
        << endl;

    out << "triangles = [[0,3,2], [0,2,1], [3,0,4], [1,2,5], [0,5,4], [0,1,5],  [5,2,4], [4,2,3], ]);"
        << endl;

    return out.str();
}

void TriPrism::print_ast(int indent) const
{
    cout << "//- ";
    cout << spaces(indent);

    //-- Print the prisma's properties
    cout << "TRIPRISM(" << sx << "," << sy << "," << sz << ")";

    //-- Print the object's properties
    print_properties();
}

//--Para clonarlo
TriPrism& TriPrism::clone() const
{
    TriPrism* prisma = new TriPrism(this->sx, this->sy, this->sz);
    prisma->set_dynamic(true);

    return *prisma;
}

/*
 OpenSCAD: TriPrism
 -------------------
 polyhedron ( points = [[0,0,Z], [X,0,Z], [X,-Y/2,0], [0,-Y/2,0], [0,Y/2,0], [X,Y/2,0], ],
 triangles = [[0,3,2], [0,2,1], [3,0,4], [1,2,5], [0,5,4], [0,1,5],  [5,2,4], [4,2,3], ]);

 ++++ NOTA: Para hacer prisma de triángulo equilátero, poner en altura: sz=sy*sin(60) ++++

 ejemplo: " TriPrism miTriPrism(5,50,43.3); "
 */
