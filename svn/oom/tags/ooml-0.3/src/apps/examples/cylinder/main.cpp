#include "oom.h"


int main()
{
    //Scenario where the objects will be added
    Scenario scenario;

	// Cylinder of radius 10 and height 20
	Cylinder myCylinder(10,20);
	//Set the number of faces of the cylinder to 100
	myCylinder.num_faces(100);
   scenario.add_object("my cilinder", myCylinder);

	// Cylinder of base radius 10 and top radius 0 (cone). Height 20;
	Cylinder myCone(10,0,20);
	//Set the number of faces of the cone to 10
	myCone.num_faces(50);
	scenario.add_object("translated cone", myCone.rotate(90,0,0));

	//generate OpenScad code for all the objects in the scenario
	scenario.gen_scad();

	return 0;
}






