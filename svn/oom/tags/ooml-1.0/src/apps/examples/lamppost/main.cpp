#include "oom.h"


//-- A simple lamppost... or a kind of.. :-)
Obj lamppost(double height, double width)
{

    Obj head = Cylinder(height/3, width*2);
    Obj lamppost = Cylinder(height, width) + head.translate(0,0,height/2);

    //-- Put the lampost on the ground z=0
    lamppost = lamppost.translate(0,0,height/2);

    return lamppost;
}

int main()
{
    //-- Create different lampposts

    Scenario scenario;

	 scenario["lamp1"]=lamppost(50,4);
	 scenario["lamp2"]=lamppost(50,4).translate(-10,30,0);
	 scenario["lamp3"]=lamppost(80,4).translate(40,0,0);
	 scenario["lamp4"]=lamppost(100,4).translate(50,-50,0);
	 scenario["ground"]=Cube(200,200,2);

    //generate openscad object
	 cout << scenario.gen_scad();

	return 0;
}






