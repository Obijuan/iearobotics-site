#ifndef GEOMFIGURE_H
#define GEOMFIGURE_H

class GeomFigure
{
public:
    GeomFigure();
	 virtual double area()=0;
	 virtual double perimeter()=0;
};

class Rectangle:public GeomFigure{
public:

	 Rectangle(double side_a, double side_b);
	 virtual double area(); //el modificador virtual no es necesario
	 virtual double perimeter(); //el modificador virtual no es necesario

	 void setSideA(double side_a);
	 void setSideB(double side_b);

	 double side_a;
	 double side_b;
};

class Square:public Rectangle{
public:

	 Square(double side);
	 double area();
	 double perimeter();

	 void setSides(double sides);
};

class Triangle:public GeomFigure{
public:
	 Triangle(double side_a, double side_b, double side_c);

	 double area();
	 double perimeter();

	 double side_a;
	 double side_b;
	 double side_c;
};

#endif // GEOMFIGURE_H
