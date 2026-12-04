#ifndef PATH2D_H
#define PATH2D_H

#include <vector>
#include "point2d.h"

using namespace std;

class Path2D
{
public:
    Path2D();

	 /**
		* Computes the length of path
		* @return total length of the path.
		*/
	 double computeLength();

	 /**
		* Adds a point to the path
		* @param p Point to add to the path
		*/
	 void add_point(Point2D);

	 /**
		* Clears the Path
		*/
	 void clear();

private:
	 vector<Point2D> way_point; //<! the sequence of points composing the path.
};

#endif // PATH2D_H
