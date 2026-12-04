#include "segment2d.h"

#include <math.h>

using namespace std;

Segment2D::Segment2D()
{
	 init.x=init.y=end.x=end.y=0;
}

double Segment2D::getLength(){
	 return init.distanceTo(end);
}

double Segment2D::getArgument(){
	 double x_inc = end.x - init.x;
	 double y_inc = end.y - init.y;

	 return atan2(y_inc, x_inc);
}





