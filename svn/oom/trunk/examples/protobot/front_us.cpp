/**********************************************************************
 *
 * This code is part of the OOML project
 * Authors: Alberto Valero-Gomez, Nieves Cubo, Mario Almagro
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


#include <core.h>
#include <components.h>
#include <parts.h>
#include <core/Math.h>

#include <iostream>
#include <fstream>

using namespace std;

Component front_us()
{
	 Component body = RoundedTablet(54.5,30,3,5,true,true,false,false);
	 body.translate(0,12.5,1.5);

	 Polygon<Point2D> triangle;
	 triangle.addPoint(Point2D(54.5/2,0));
	 triangle.addPoint(Point2D(-54.5/2,0));
	 triangle.addPoint(Point2D(0,-54.5/2*sin(deg2rad(20))));
	 Component body_head = PolygonalPrism(triangle,3);

	 body = body + body_head.translate(0,-2.5,0);

     Component arduino = ArduinoUNO::getBoard(2,20).rotate(0,0,-90).translate(-26.75,80,5);


	 double sx,sy,thickness;

	 sx = SeeedUSSensor().getData().sx;
	 sy = SeeedUSSensor().getData().sy;
	 thickness = SeeedUSSensor().getData().board_thickness;


	 Component ussupport1 = RoundedTablet(1.2*sx,1.3*sy,3.5, 6, true, false , false, false)
				- SeeedUSSensor().translate(0,0,-thickness-1.75);
	 Component ussupport2 = RoundedTablet(1.2*sx,1.3*sy,3.5, 6, false, true , false, false)
				- SeeedUSSensor().translate(0,0,-thickness-1.75);

	 ussupport1.rotate(0,20,0);
	 ussupport2.rotate(0,-20,0);

	 double x_trans = 1.2*sx/2 * cos (deg2rad(20));

	 ussupport1.translate(x_trans-0.65,0,0);
	 ussupport2.translate(-x_trans+0.65,0,0);

	 Component us2support = ussupport1 + ussupport2;
	 us2support.rotate(90,0,0).translate(0,-5,1.3*sy/2);

	 ofstream os("ir_support.scad");

	 Component usplugin = body + us2support;
	 usplugin.translate(0,-2.5,0);
	 usplugin = usplugin - arduino;

	 return usplugin;
}


Component back_us()
{
     Component body = RoundedTablet(20,28,2.5,9,false,false,true,true)
             - Cylinder(2,4,50,true).translate(0,-8,0);

     double sx,sy,thickness;

     sx = SeeedUSSensor().getData().sx;
     sy = SeeedUSSensor().getData().sy;
     thickness = SeeedUSSensor().getData().board_thickness;


     Component ussupport = RoundedTablet(1.2*sx,1.3*sy,3.5, 6)
             - SeeedUSSensor().mirror(0,0,1).translate(0,0,3.75);

     ussupport.rotate(90,0,0);

     body.translate(0,-14+1.75,1.3*sy/2-1.25);
     Component usplugin = body + ussupport;

     return usplugin;
}

Component getBackUS(){

    double thickness;

    thickness = SeeedUSSensor().getData().board_thickness;

    Component us = SeeedUSSensor(false).mirror(0,0,1).translate(0,0,3.5);

    us.rotate(90,0,0);

    return us;
}
