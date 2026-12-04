#include "oom.h"

int main()
{
	// Cube of lengths: 10, 20, 30
	Cube myCube(10,20,30);

	//generate OpenScad code of myCube
	cout << myCube.gen_scad();

	//create a new object translating myCube;
	Obj translatedCube = myCube.translate(20,35,-5);

	//generate OpenScad code of the translated cube;
	cout << translatedCube.gen_scad();

	return 0;
}






