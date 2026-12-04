#include "pose.h"
#include <fstream>
#include <string>

ostream& operator << (ostream& os,const Pose& scan)
{
	os<<scan.x<<" "<<scan.y<<" "<<scan.theta<<" ";
	return os;
}

Pose::Pose()
{
	x=y=theta=0;
}
