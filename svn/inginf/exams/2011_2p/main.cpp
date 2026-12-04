#include "geomfigure.h"
#include "iostream"

using namespace std;

Triangle operator*(int s, Triangle & tri){
	 Triangle stri(tri.side_a, tri.side_b, tri.side_c);

	 stri.side_a = s * stri.side_a;
	 stri.side_b = s * stri.side_b;
	 stri.side_c = s * stri.side_c;

	 return stri;
}

int main(void){
	 GeomFigure* cuadrado;
	 cuadrado = new Square(3);
	 double area = cuadrado->area(); //area = 3*3

	 cout << "El area es "<< area << endl;

	 /** THIS WAS AN ERROR ON THE PROBLEM*/
	 //cuadrado->setSides(5); //el lado del cuadrado vale 5.

	 delete cuadrado;

	 GeomFigure* rectangulo;
	 rectangulo = new Rectangle(3,2);
	 double perimeter = rectangulo->perimeter(); //perimeter = 3+3+2+2

	 cout << "El perimetro es " << perimeter << endl;
	 delete rectangulo;

	 Triangle triangle(2,4,5); //un triángulo de lados 2,4,5
	 Triangle otro = 2*triangle;//un triángulo de lados 4, 8, 10
	 double per = otro.perimeter(); // per = 4+8+10

	 cout << "El perimetro es " << per << endl;

	 return 0;

}
