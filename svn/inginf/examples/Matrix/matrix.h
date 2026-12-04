#ifndef MATRIX_H
#define MATRIX_H

#include <istream>
#include <ostream>
#include <iostream>

using namespace std;

class Matrix
{
public:
	 Matrix(int rows, int cols);
	 void size(int& rows, int& cols);
	 double* operator[](const int& i);
private:
	 int rows;
	 int cols;
	 double * data;
};

Matrix operator+(Matrix & a, Matrix & b);
istream& operator >> (istream& is, Matrix & mat);
ostream& operator << (ostream& os, Matrix & mat);



#endif // MATRIX_H





