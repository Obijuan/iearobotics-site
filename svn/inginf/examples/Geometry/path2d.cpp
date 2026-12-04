#include "path2d.h"

Path2D::Path2D()
{
	 way_point.clear();
}

double Path2D::computeLength(){

	 double length=0;

	 //There is no path
	 if (way_point.size()<=1) return 0;

	 //else
	 for (int i=0; i < (way_point.size() - 1) ; i++ ){
		  length+=way_point[i].distanceTo(way_point[i+1]);
	 }

	 return length;
}

void Path2D::add_point(Point2D p){
	 way_point.push_back(p);
}

void Path2D::clear(){
	 way_point.clear();
}



