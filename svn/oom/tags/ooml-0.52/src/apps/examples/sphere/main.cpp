#include "oom.h"
#include "math.h"

using namespace std;

int main()
{
	// Sphere of radius 20 mm
	Sphere sphere(20);
	sphere.num_faces(100);

	//make a circle of radius 100 of spheres

	for (int i=0; i<360; i+=30){

		//compute circle coordinates
		double angle = M_PI*i/180.;
		double r = 100.;
		double x = r*cos(angle);
		double y = r*sin(angle);

		//translate the sphere to the coordinates and change de color
		Obj curr_sphere = sphere.translate(x,y,0).color(double(i)/360.,(360.-i)/360,0.5);

		//generate OpenScad Code
		cout << curr_sphere.gen_scad();
	}

	return 0;
}






