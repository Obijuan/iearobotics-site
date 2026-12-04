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

#include "RoundedCube.h"

int RoundedCube::num = 0;

RoundedCube::RoundedCube(double x,
                         double y,
                         double z,
                         double r,
                         bool one,
                         bool two,
                         bool three,
                         bool four)
{
    if (x < 1) {
        _x_side = 1;
    }
    else {
        _x_side = x;
    }

    if (y < 1) {
        _y_side = 1;
    }
    else {
        _y_side = y;
    }

    if (z < 1) {
        _z_side = 1;
    }
    else {
        _z_side = z;
    }

    _r_round = r;
    if (2 * _r_round > x) {
        _r_round = x / 2;
    }
    if (2 * _r_round > y) {
        _r_round = y / 2;
    }

    this->_one = one;
    this->_two = two;
    this->_three = three;
    this->_four = four;
}

string RoundedCube::gen_scad(int indent) const
{
    Cube body(_x_side - 2 * _r_round, _y_side - 2 * _r_round, _z_side - 2 * _r_round);

    Cube flat_updown(_x_side - 2 * _r_round, _y_side - 2 * _r_round, 2 * _r_round);
    Cube flat_rightleft(_x_side - 2 * _r_round, 2 * _r_round, _z_side - 2 * _r_round);
    Cube flat_frontback(2 * _r_round, _y_side - 2 * _r_round, _z_side - 2 * _r_round);
    Cube corner(2 * _r_round, 2 * _r_round, 2 * _r_round);

    Obj round_cube = body + flat_updown.translate(0, 0, _z_side / 2 - _r_round);
    round_cube = round_cube + flat_updown.translate(0, 0, -(_z_side / 2 - _r_round));
    round_cube = round_cube + flat_rightleft.translate(0, _y_side / 2 - _r_round, 0);
    round_cube = round_cube + flat_rightleft.translate(0, -(_y_side / 2 - _r_round), 0);
    round_cube = round_cube + flat_frontback.translate(_x_side / 2 - _r_round, 0, 0);
    round_cube = round_cube + flat_frontback.translate(-(_x_side / 2 - _r_round), 0, 0);

    Obj round_sidex = Cylinder(_x_side - 2 * _r_round, _r_round);
    round_sidex = round_sidex.rotate(0, 90, 0);
    Obj round_sidey = Cylinder(_y_side - 2 * _r_round, _r_round);
    round_sidey = round_sidey.rotate(90, 0, 0);
    Cylinder round_sidez(_z_side - 2 * _r_round, _r_round);

    round_cube = round_cube + round_sidex.translate(0, _y_side / 2 - _r_round, _z_side / 2 - _r_round);
    round_cube = round_cube + round_sidex.translate(0, -(_y_side / 2 - _r_round), _z_side / 2 - _r_round);
    round_cube = round_cube + round_sidex.translate(0, _y_side / 2 - _r_round, -(_z_side / 2 - _r_round));
    round_cube = round_cube + round_sidex.translate(0, -(_y_side / 2 - _r_round), -(_z_side / 2 - _r_round));

    round_cube = round_cube + round_sidey.translate(_x_side / 2 - _r_round, 0, _z_side / 2 - _r_round);
    round_cube = round_cube + round_sidey.translate(-(_x_side / 2 - _r_round), 0, _z_side / 2 - _r_round);
    round_cube = round_cube + round_sidey.translate(_x_side / 2 - _r_round, 0, -(_z_side / 2 - _r_round));
    round_cube = round_cube + round_sidey.translate(-(_x_side / 2 - _r_round), 0, -(_z_side / 2 - _r_round));

    round_cube = round_cube + round_sidez.translate(_x_side / 2 - _r_round, _y_side / 2 - _r_round, 0);
    round_cube = round_cube + round_sidez.translate(-(_x_side / 2 - _r_round), _y_side / 2 - _r_round, 0);
    round_cube = round_cube + round_sidez.translate(_x_side / 2 - _r_round, -(_y_side / 2 - _r_round), 0);
    round_cube = round_cube + round_sidez.translate(-(_x_side / 2 - _r_round), -(_y_side / 2 - _r_round), 0);

    Sphere round_corner(_r_round);

    round_cube = round_cube + round_corner.translate(_x_side / 2 - _r_round, _y_side / 2 - _r_round, _z_side / 2 - _r_round);
    round_cube = round_cube + round_corner.translate(-(_x_side / 2 - _r_round), _y_side / 2 - _r_round, _z_side / 2 - _r_round);
    round_cube = round_cube + round_corner.translate(_x_side / 2 - _r_round, -(_y_side / 2 - _r_round), _z_side / 2 - _r_round);
    round_cube = round_cube + round_corner.translate(_x_side / 2 - _r_round, -(_y_side / 2 - _r_round), -(_z_side / 2 - _r_round));
    round_cube = round_cube + round_corner.translate(-(_x_side / 2 - _r_round), -(_y_side / 2 - _r_round), _z_side / 2 - _r_round);
    round_cube = round_cube + round_corner.translate(-(_x_side / 2 - _r_round), -(_y_side / 2 - _r_round), -(_z_side / 2 - _r_round));
    round_cube = round_cube + round_corner.translate((_x_side / 2 - _r_round), (_y_side / 2 - _r_round), -(_z_side / 2 - _r_round));
    round_cube = round_cube + round_corner.translate(-(_x_side / 2 - _r_round), (_y_side / 2 - _r_round), -(_z_side / 2 - _r_round));

    return round_cube.gen_scad();
}

void RoundedCube::print_ast(int indent) const
{
    cout << "RoundedCube("
         << fixed
         << _x_side
         << ","
         << _y_side
         << ","
         << _z_side
         << ","
         << _r_round
         << ") ";

    //-- Print the object's properties
    print_properties();
}

RoundedCube& RoundedCube::clone() const
{
    debug("RoundedCube: clone!");
    RoundedCube* t = new RoundedCube(_x_side, _y_side, _z_side, _r_round, _one, _two, _three, _four);
    t->set_dynamic(true);

    return *t;
}
