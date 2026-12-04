#ifndef __MRCORE__POSE__H
#define __MRCORE__POSE__H

#include <iostream>
#include <vector>
#include <cmath>

using namespace std;

class Pose
{
	///Text stream serializers (files)
	friend ostream& operator << (ostream& os,const Pose& scan);

public:
	Pose();
	Pose(double xi,double yi,double thetai){x=xi;y=yi;theta=thetai;}
	virtual ~Pose(){}
// 
// name: thetaWith
// @param Pose point: the point with which we want to calculate the angle
// @return Angle of the line joining of the actual pose and the passed pose with respect to the X Axis.
   inline double thetaWith(Pose p){return atan2(p.y - y, p.x - x);}
// 
// name: distTo
// @param Pose point: the point to which we want to calculate the distance
// @return Distance of the actual pose to the passed pose.
	inline double distTo(Pose p){return sqrt( (x-p.x)*(x-p.x) + (y-p.y)*(y-p.y) );}

	void draw();//<OpenGL draw
		
	double x,y,theta;
};


#endif
