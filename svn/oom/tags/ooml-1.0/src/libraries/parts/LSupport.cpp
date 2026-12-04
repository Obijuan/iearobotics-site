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

#include "LSupport.h"

string LSupport::gen_scad(int indent) const
{
    Obj obj = gen_expression();
    return obj.gen_scad(indent);
}

void LSupport::print_ast(int indent) const
{
    cout << "//- ";
    spaces(indent);

    //-- Print the figure's properties
    cout << "LSUPPORT("
         << _heightV
         << ","
         << _heightH
         << ","
         << _width
         << ","
         << _depth
         << ","
         << _num_holes
         << ","
         << _support
         << ")";

    //-- Print the object's properties
    print_properties();
}

LSupport& LSupport::clone() const
{
    LSupport* lsupport = new LSupport(_heightV, _heightH, _width, _num_holes, _num_holes, _support);
    lsupport->set_dynamic(true);
    return *lsupport;
}

Obj LSupport::gen_expression() const
{
    if (_heightH >= 20 && _heightV >= 20 && _width >= 10) {
        int space, aux;

        // auxiliary piece
        Obj pieceAux = Cube(_width, _depth, _depth).translate(0, _depth / 2, _depth / 2);

        // vertical subpiece
        Obj pieceV = Cube(_width, _depth, _heightV).translate(0, _depth / 2, (_heightV / 2) + _depth);
        // horizontal subpiece
        Obj pieceH = Cube(_width, _heightH, _depth).translate(0, (_heightH / 2) + _depth, _depth / 2);

        // define space between holes and draw it
        if (_num_holes < 3) { // one side
            // vertical space
            space = _heightV / _num_holes;
            if (space < 4) {
                cerr << "Error: space between holes insufficient. Try increasing < heightV >."
                     << endl;
            }

            // draw vertical holes
            aux = space / 2;
            for (int i = 0; i <= _num_holes; i++) {
                pieceV = pieceV - Cylinder(_depth * 3, _radiusV).rotate(90, 0, 0).translate(0, 0, aux + _depth);
                aux += space;
            }

            // horizontal space
            space = _heightH / _num_holes;
            if (space < 4) {
                cerr << "Error: space between holes insufficient. Try increasing < heightH >."
                     << endl;
            }

            // draw horizontal holes
            aux = space / 2;
            for (int i = 0; i <= _num_holes - 1; i++) {
                pieceH = pieceH - Cylinder(_depth * 3, _radiusH).translate(0, aux + _depth, 0);
                aux += space;
            }
        }
        else if ((_num_holes > 3) && ((_num_holes % 2) == 0)) { // two sides
            space = _heightV / (_num_holes / 2);
            if (space < 4) {
                cerr << "Error: space between holes insufficient. Try increasing < heightV >."
                     << endl;
            }

            // draw vertical holes
            aux = space / 2;
            for (int i = 0; i < _num_holes / 2; i++) {
                pieceV = pieceV - Cylinder(_depth * 3, _radiusV).rotate(90, 0, 0).translate((_width / 3), 0, aux + _depth);
                pieceV = pieceV - Cylinder(_depth * 3, _radiusV).rotate(90, 0, 0).translate((_width / 3) * -1, 0, aux + _depth);
                aux += space;
            }

            // horizontal space
            space = _heightH / (_num_holes / 2);
            if (space < 4) {
                cerr << "Error: space between holes insufficient. Try increasing < heightH >."
                     << endl;
            }

            // draw horizontal holes
            aux = space / 2;
            for (int i = 0; i < _num_holes / 2; i++) {
                pieceH = pieceH - Cylinder(_depth * 3, _radiusH).translate((_width / 3), aux + _depth, 0);
                pieceH = pieceH - Cylinder(_depth * 3, _radiusH).translate((_width / 3) * -1, aux + _depth, 0);
                aux += space;
            }
        }
        else {
            cerr << "Error: number of holes higher than 3 and not even number. Try even numbers e.g. < 4, 6, 8, ... >."
                 << endl;
        }

        // union of all pieces
        Obj piece = pieceV + pieceAux + pieceH;

        // add polygonal support
        if (_support) {
            double x = _width / 2.5;
            double y = _heightH / 2;
            double z = _heightV / 2;
            int more = 10;
            Obj supporting = Cube(x, y, z) - Cube(x + more, sqrt(pow(y, 2) + pow(z, 2)), sqrt(pow(y, 2) + pow(z, 2))).rotate(45, 0, 0).translate(0, y / 2, z / 2);
            piece = piece + supporting.translate(0, y / 2 + _depth, z / 2 + _depth);
        }

        return piece;
    }
    else {
        cerr << "Error: dimensions too small. Minimum dimensions: (20,20,10).";
        return Obj();
    }
}
