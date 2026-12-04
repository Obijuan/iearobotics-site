#include "mass.h"

double Mass::nextPosition(double f, double At, double &v, double &a){
	 a = f/m;
	 v = v + a*At;
	 x = x + v*At + a*t*t/2;

	 return x;
}
