#include "point2d.h"
#include <math.h>

using namespace std;

Point2D::Point2D()
{
	 x=y=0;
}

double Point2D::distanceTo(Point2D p){
	 double distance;
	 distance = sqrt( (x-p.x)*(x-p.x) + (y-p.y)*(y-p.y) );
	 return distance;
}

void Point2D::getPolars(double &r, double& theta){
	 r = sqrt(x*x + y*y);
	 theta = atan2(y,x);
}
