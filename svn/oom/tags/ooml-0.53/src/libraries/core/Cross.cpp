/**********************************************************************
 *
 * This code is part of the OOML project
 * Authors: Rodrigo Azofra & OOML Developers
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
#include <iostream>
#include "Cross.h"

using namespace std;

Cross::Cross(double _lng, double _wdth, double _thcknss, double _pstn)
{
	if(_pstn > _lng) _pstn=_lng;

	lng=sqrt(_lng*_lng);
	wdth=sqrt(_wdth*_wdth);
	thcknss=sqrt(_thcknss*_thcknss);
	pstn=sqrt(_pstn*_pstn);
		
	debug("Cross construct!");
}

string Cross::gen_scad(int indent) const
{
	stringstream out;
	spaces(indent);
	
	out << "//Cross code:" << endl;
	out << "union(){" << endl;
	out << "	translate([0," << (-thcknss/2) << "," << (-thcknss/2) << "])" << endl;
	out << "		cube(["<< lng << "," << thcknss << "," << thcknss << " ],center=false);" << endl;
	out << "	translate(["<< pstn <<","<< (-wdth/2) <<"," << (-thcknss/2) << " ])" << endl;
	out << "		cube(["<< thcknss <<","<< wdth <<"," << thcknss <<"],center=false);" << endl;
	out << "}" << endl;
	out << "//End code." << endl;
	
	return out.str();
}

void Cross::print_ast(int indent) const
{
    cout << "//- ";
    spaces(indent);

    //-- Print the cube's properties
    cout << "Cross("<< lng << "," << wdth << "," << thcknss << "," << pstn << ")";

    //-- Print the object's properties
    print_properties();

}

Cross& Cross::clone() const
{
    Cross* cross = new Cross(lng,wdth,thcknss,pstn);
    cross->set_dynamic(true);

    return *cross;
}
