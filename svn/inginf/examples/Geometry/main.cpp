#include "path2d.h"
#include "segment2d.h"
#include "point2d.h"

#include <iostream>

using namespace std;

int main()
{
	 Point2D init;
	 cout << "La x vale: " << init.x << ", la y vale: " << init.y << endl;
	 init.x=2;
	 init.y=3;
	 cout << "La x ahora vale: " << init.x << ", la y vale: " << init.y << endl;

	 Point2D end;
	 end.x=1;
	 end.y=1;

	 cout << "La distancia: " << init.distanceTo(end) << endl;



	 return 0;
}







