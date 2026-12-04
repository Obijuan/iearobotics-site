/**********************************************************************
 *
 * This code is part of the OOML project
 * Authors: Juan Gonzalez-Gomez, Alberto Valero-Gomez
 *
 * OOML is licenced under the Common Creative License,
 * Attribution-ShareAlike 3.0
 *
 * You are free:
 *   - to Share - to copy, distribute and transmit the work
 *   - to Remix - to adapt the work
 *
 * Under the following conditions:
 *   - Attribution. You must attribute the work in the manner specified
 *     by the author or licensor (but not in any way that suggests that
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

#include "Roundedcube.h"

int RoundedCube::num = 0;

RoundedCube::RoundedCube(double x, double y, double z, double r, bool one, bool two, bool three, bool four)
{
	 if (x<1) x_side=1;
	 else x_side = x;

	 if (y<1) y_side=1;
	 else y_side = y;

	 if (z<1) z_side=1;
	 else z_side = z;

	 r_round = r;
	 if (2*r_round > x) r_round = x/2;
	 if (2*r_round > y) r_round = y/2;


	 this->one=one; this->two=two; this->three=three; this->four=four;
}

string RoundedCube::gen_scad(int indent) const
{
	 Cube body(x_side-2*r_round , y_side-2*r_round , z_side-2*r_round);

	 Cube flat_updown(x_side-2*r_round , y_side-2*r_round , 2*r_round);
	 Cube flat_rightleft(x_side-2*r_round , 2*r_round , z_side-2*r_round);
	 Cube flat_frontback(2*r_round , y_side-2*r_round , z_side-2*r_round);
	 Cube corner(2*r_round,2*r_round,2*r_round);

	 Obj round_cube = body + flat_updown.translate(0,0,z_side/2-r_round);
	 round_cube = round_cube + flat_updown.translate(0,0,-(z_side/2-r_round));
	 round_cube = round_cube + flat_rightleft.translate(0,y_side/2-r_round,0);
	 round_cube = round_cube + flat_rightleft.translate(0,-(y_side/2-r_round),0);
	 round_cube = round_cube + flat_frontback.translate(x_side/2-r_round,0,0);
	 round_cube = round_cube + flat_frontback.translate(-(x_side/2-r_round),0,0);

	 Obj round_sidex = Cylinder(r_round,x_side-2*r_round);
	 round_sidex = round_sidex.rotate(0,90,0);
	 Obj round_sidey = Cylinder(r_round,y_side-2*r_round);
	 round_sidey = round_sidey.rotate(90,0,0);
	 Cylinder round_sidez(r_round,z_side-2*r_round);

	 round_cube = round_cube + round_sidex.translate(0,y_side/2-r_round,z_side/2-r_round);
	 round_cube = round_cube + round_sidex.translate(0,-(y_side/2-r_round),z_side/2-r_round);
	 round_cube = round_cube + round_sidex.translate(0,y_side/2-r_round,-(z_side/2-r_round));
	 round_cube = round_cube + round_sidex.translate(0,-(y_side/2-r_round) ,-(z_side/2-r_round));

	 round_cube = round_cube + round_sidey.translate(x_side/2-r_round, 0 , z_side/2-r_round);
	 round_cube = round_cube + round_sidey.translate(-(x_side/2-r_round), 0, z_side/2-r_round);
	 round_cube = round_cube + round_sidey.translate(x_side/2-r_round, 0, -(z_side/2-r_round));
	 round_cube = round_cube + round_sidey.translate(-(x_side/2-r_round), 0 ,-(z_side/2-r_round));

	 round_cube = round_cube + round_sidez.translate(x_side/2-r_round, y_side/2-r_round,0);
	 round_cube = round_cube + round_sidez.translate(-(x_side/2-r_round), y_side/2-r_round,0);
	 round_cube = round_cube + round_sidez.translate(x_side/2-r_round, -(y_side/2-r_round),0);
	 round_cube = round_cube + round_sidez.translate(-(x_side/2-r_round), -(y_side/2-r_round),0);

	 Sphere round_corner(r_round);

	 round_cube = round_cube + round_corner.translate(x_side/2 - r_round , y_side/2 -r_round , z_side/2 - r_round);
	 round_cube = round_cube + round_corner.translate(-(x_side/2 - r_round) , y_side/2 -r_round , z_side/2 - r_round);
	 round_cube = round_cube + round_corner.translate(x_side/2 - r_round , -(y_side/2 -r_round) , z_side/2 - r_round);
	 round_cube = round_cube + round_corner.translate(x_side/2 - r_round , -(y_side/2 -r_round) , -(z_side/2 - r_round));
	 round_cube = round_cube + round_corner.translate(-(x_side/2 - r_round) , -(y_side/2 -r_round) , z_side/2 - r_round);
	 round_cube = round_cube + round_corner.translate(-(x_side/2 - r_round) , -(y_side/2 -r_round) , -(z_side/2 - r_round));
	 round_cube = round_cube + round_corner.translate((x_side/2 - r_round) , (y_side/2 -r_round) , -(z_side/2 - r_round));
	 round_cube = round_cube + round_corner.translate(-(x_side/2 - r_round) , (y_side/2 -r_round) , -(z_side/2 - r_round));

	 return round_cube.gen_scad();
}

void RoundedCube::print_ast(int indent) const
{
	 cout << "RoundedCube(" << fixed << x_side << "," << y_side << "," << z_side << "," <<r_round << ") ";

	 //-- Print the object's properties
	 print_properties();
}


RoundedCube& RoundedCube::clone() const
{
	 debug("RoundedCube: clone!");
	 RoundedCube* t = new RoundedCube(x_side,y_side,z_side,r_round,one,two,three,four);
	 t->set_dynamic(true);

	 return *t;
}







