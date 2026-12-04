/**********************************************************************
 *
 * This code is part of the OOML project
 *
 * @author[creator] Rodrigo Azofra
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
#include "Link.h"

using namespace std;

Link::Link(double _lng, double _wdth, double _r1, double _r2, bool _parallel)
{
	lng = _lng;
	wdth = _wdth;
	r1 = _r1;
	r2 = _r2;
	parallel = _parallel;

	debug("Link construct!");
}

string Link::gen_scad(int indent) const
{
	stringstream out;
	spaces(indent);
	if(parallel)
	{
	out << " //Link code:" << endl;
	out << "difference(){" << endl;
	out << "	union(){" << endl;
	out << "		translate(["<< lng/2 <<",0,0]){" << endl;
	out << "			cube(size=["<< lng <<","<< wdth <<","<< wdth <<"],center=true);" << endl;
	out << "		}" << endl;
	out << "		cylinder("<< wdth <<","<< wdth/2 <<","<< wdth/2 <<",$fn=100,center=true);" << endl;
	out << "		translate(["<< lng <<",0,0]){" << endl;
	out << "			cylinder("<< wdth <<","<< wdth/2 <<","<< wdth/2<< ",$fn=100,center=true);" << endl;
	out << "		}" << endl;
	out << "	}" << endl;
	out << "	union(){" << endl;
	out << "		cylinder("<< wdth*1.1 <<","<< r1 <<","<< r1 <<",$fn=100,center=true);" << endl;
	out << "		translate(["<< lng <<",0,0]){" << endl;
	out << "			cylinder("<< wdth*1.1 <<","<< r2 <<","<< r2 <<",$fn=100,center=true);" << endl;
	out << "		}" << endl;
	out << "	}" << endl;
	out << "}" << endl;
	out << "//End code"<<endl;
	}
	else
	{
	out << " //Link code:" << endl;
	out << "difference(){" << endl;
	out << "	union(){" << endl;
	out << "		translate(["<< lng/2 <<",0,0]){" << endl;
	out << "			cube(size=["<< lng <<","<< wdth <<","<< wdth <<"],center=true);" << endl;
	out << "		}" << endl;
	out << "		cylinder("<< wdth <<","<< wdth/2 <<","<< wdth/2 <<",$fn=100,center=true);" << endl;
	out << "		translate(["<< lng <<",0,0]){" << endl;
	out << "			rotate([90,0,0]){" << endl;
	out << "				cylinder("<< wdth <<","<< wdth/2 <<","<< wdth/2<< ",$fn=100,center=true);" << endl;
	out << "				}" << endl;
	out << "		}" << endl;
	out << "	}" << endl;
	out << "	union(){" << endl;
	out << "		cylinder("<< wdth*1.1 <<","<< r1 <<","<< r1 <<",$fn=100,center=true);" << endl;
	out << "		translate(["<< lng <<",0,0]){" << endl;
	out << "			rotate([90,0,0]){" << endl;
	out << "				cylinder("<< wdth*1.1 <<","<< r2 <<","<< r2 <<",$fn=100,center=true);" << endl;
	out << "			}" << endl;
	out << "		}" << endl;
	out << "	}" << endl;
	out << "}" << endl;
	out << "//End code"<<endl;
	}

	return out.str();
}

void Link::print_ast(int indent) const
{
    cout << "//- ";
    spaces(indent);

    //-- Print the Link's properties
    cout << "Link("<< lng << "," << wdth << "," << r1 << "," << r2 << "," << parallel << ")";

    //-- Print the object's properties
    print_properties();

}

Link& Link::clone() const
{
    Link* link = new Link(lng,wdth,r1,r2,parallel);
    link->set_dynamic(true);

    return *link;
}
