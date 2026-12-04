#include "geomfigure.h"
#include <math.h>
#include "iostream"

using namespace std;

GeomFigure::GeomFigure()
{
}

Rectangle::Rectangle(double side_a, double side_b){
	 this->side_a=side_a;
	 this->side_b=side_b;
}

double Rectangle::area(){
	 return (side_a*side_b);
}

double Rectangle::perimeter(){
	 return (2*side_a + 2*side_b);
}

void Rectangle::setSideA(double side_a){
	 this->side_a=side_a;
}

void Rectangle::setSideB(double side_b){
	 this->side_b=side_b;
}

Square::Square(double side):Rectangle(side,side){
}

double Square::area(){
	 return (side_a*side_a);
}

double Square::perimeter(){
	 return 4*side_a;
}

void Square::setSides(double sides){
	 side_a=side_b=sides;
}

Triangle::Triangle(double side_a, double side_b, double side_c){
	 this->side_a=side_a;
	 this->side_b=side_b;
	 this->side_c=side_c;
}

double Triangle::area(){
	 double r = (side_a+side_b+side_c)/2;
	 double area = sqrt( r*(r-side_a)*(r-side_b)*(r-side_c) );
	 return area;
}

double Triangle::perimeter(){
	 return (side_a + side_b + side_c);
}







