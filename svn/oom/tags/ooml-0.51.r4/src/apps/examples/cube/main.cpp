#include "oom.h"
#include <fstream>

int main()
{
	// Cube of lengths: 10, 20, 30
	Cube myCube(10,20,30);

	//create a new object translating myCube;
	Obj translatedCube = myCube.translate(20,35,-5);

	ofstream file("cube.scad");
	if (file){
		//generate OpenScad code of the translated cube and save it into file;
		file << translatedCube.gen_scad() << endl;
		file.close();
	}else{
		cerr << "Error, cannot open the file" << endl;
	}

	cout << "Done" << endl;
	
	return 0;
}






