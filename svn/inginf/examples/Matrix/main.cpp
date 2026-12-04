#include "matrix.h"

int main(void){
	 int rows,cols;
	 cout << "Introducir numero de filas: ";
	 cin >> rows;
	 cout << "Introducir numero de columnas: ";
	 cin >> cols;
	 Matrix matra(rows,cols);
	 Matrix matrb(rows,cols);

	 cout << "Introducir la matriz 1 con formato [[a11 a12 a13][a21 a22 a23]...[an1 an2 an3]]" << endl;
	 cin >> matra;

	 cout << "Introducir la matriz 2 con formato [[a11 a12 a13][a21 a22 a23]...[an1 an2 an3]]" << endl;
	 cin >> matrb;

	 Matrix suma = matra + matrb;

	 cout << "La matriz suma es: " << suma;
}
