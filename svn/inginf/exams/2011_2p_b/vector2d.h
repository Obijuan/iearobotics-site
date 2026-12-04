#ifndef VECTOR2D_H
#define VECTOR2D_H

class Vector2D
{
public:
    Vector2D();
	 virtual double mod()=0;
	 virtual double arg()=0;
};

class PolarVector: public Vector2D{
public:
	 PolarVector(double r=0, double arg=0);

	 double mod();
	 double arg();
	 void toCartesianCoords(double & x, double & y);
	 void setMod(double mod);
	 void setArg(double arg);

	 double r;
	 double theta;
};

class CartesianVector: public Vector2D{
public:
	 CartesianVector(double x=0, double y=0);

	 double mod();
	 double arg();
	 void toPolarCoords(double & r, double & theta);
	 void setX(double x);
	 void setY(double y);

	 double x;
	 double y;
};

#endif // VECTOR2D_H
