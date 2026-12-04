#include "oom.h"
 
 
int main()
{
 
   // Cylinder of radius 10 and height 20
   Cylinder myCylinder(10,20);
 
   //Set the number of faces of the cylinder to 100
   myCylinder.num_faces(100);
   //generate OpenScad code
	cout << myCylinder.gen_scad();
 
 
   // Cylinder of base radius 10 and top radius 0 (cone). Height 20;
   Cylinder myCone(10,0,20);
   //Set the number of faces of the cone to 10
   myCone.num_faces(50);

	
   //rotate, translate, and generate OpenScad code
	cout << myCone.rotate(90,0,0).translate(0,0,30).gen_scad();
 
   return 0;
}






