#ifndef SEGMENT2D_H
#define SEGMENT2D_H

#include "point2d.h"

class Segment2D
{
public:
    Segment2D();

	 Point2D init;
	 Point2D end;

	 /**
		* Computes the Length of the segment
		* @return segment length
		*/
	 double getLength();
	 /**
		* Computes the Argument (angle with OX axis) of the Segment
		* @return argument
		*/
	 double getArgument();
};

#endif // SEGMENT2D_H
