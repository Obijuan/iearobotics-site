#ifndef POINT2D_H
#define POINT2D_H

class Point2D
{
public:
    Point2D();

	 double x; //<! x coordinate
	 double y; //<! y coordinate

	 double distanceTo(Point2D p);
	 void getPolars(double& r, double& theta);
};

#endif // POINT2D_H
