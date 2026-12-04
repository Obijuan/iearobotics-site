#include "matrix.h"

Matrix::Matrix(int rows, int cols)
{
	 this->rows=rows; this->cols=cols;
	 data = new double[rows*cols];

}

void Matrix::size(int & rows, int & cols){
	 rows=this->rows;
	 cols=this->cols;
}

Matrix operator+(Matrix & a, Matrix & b){
	 int rowsa,colsa, rowsb, colsb;
	 a.size(rowsa,colsa);
	 b.size(rowsb, colsb);
	 if (rowsa != rowsb || colsa != colsb){
		  Matrix mat(0,0);
		  std::cerr << "dimensions do not match" << endl;
		  return mat;
	 }

	 Matrix mat(rowsa,colsa);
	 for (int i=0;i<rowsa;i++){
		  for(int j=0; j<colsa; j++){
				mat[i][j]=a[i][j]+b[i][j];
		  }
	 }

	 return mat;


}

double* Matrix::operator [](const int& i){
	 return &(data[i*cols]);
}

istream& operator >> (istream& is, Matrix & mat){
	 int cols, rows;
	 mat.size(rows,cols);

	 char aux1,aux2;

	 is >> aux1 >> aux2;

	 if ( aux1 != '[' || aux2 != '[' ){
		  cerr << "Matriz incorrecta, no empieza por [[" << endl;
		  return is;
	 }

	 for (int i=0;i<rows;i++){
		  for (int j=0;j<cols;j++){
				double value;
				cin >> value;
				mat[i][j]=value;
		  }
		  is >> aux1 >> aux2;

		  if ( ( i<(rows-1) ) &&  ( aux1 != ']' || aux2 != '[' ) ){
				cerr << "Matriz incorrecta, cambio de fila no es ][" << endl;
				return is;
		  }

		  if ( ( i==(rows-1) ) &&  ( aux1 != ']' || aux2 != ']' ) ){
				cerr << "Matriz incorrecta, no acaba por ]]" << endl;
				return is;
		  }
	 }


	 return is;
}

ostream& operator << (ostream& os, Matrix & mat){
	 int cols, rows;
	 mat.size(rows,cols);
	 cout << endl;
	 for (int i=0;i<rows;i++){
		  for (int j=0;j<cols;j++){
				cout << mat[i][j] << "\t";
		  }
		  cout << endl;
	 }
	 cout << endl;
	 return os;
}
