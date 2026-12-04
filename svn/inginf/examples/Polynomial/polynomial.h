#ifndef PLYNOMIAL_H
#define PLYNOMIAL_H

#include <vector>

using namespace std;

class Polynomial
{
public:
	 /**
		* Default Constructor
		*/
	 Polynomial();


	 /**
		* Parametrized Constructor
		*/
	 Polynomial(vector<double> cf);


	 /**
		* Computes the undefined integral
		*@return a Polynomial object with the undefined integral
		*/
	 Polynomial undef_integral();


	 /**
		* Computes de defined integral
		* @param a init limit of the integral.
		* @param b final limit of the integral.
		* @return the result of the def integral
		*/
	 double def_integral(double a, double b);


	 /**
		* Prints on the screen the polynomial
		*/
	 void print_coefs();

	 /**
		* computes the value of the polynomial at point x
		*/
	 double value(double x);

	 /**
		* returns the value of the i coef (grade i)
		*/
	 double get_coef(int i);

	 /**
		* @return the size of the Polynomial
		*/
	 unsigned int size();


private:

	 vector <double> coefs; //<! The coefs of the polynomial
};

#endif // PLYNOMIAL_H
