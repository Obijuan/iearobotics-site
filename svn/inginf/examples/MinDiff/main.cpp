#include <iostream>
#include <sstream>
#include <vector>
#include <limits.h>
#include <math.h>
#include <stdlib.h>

using namespace std;

istream& operator>>(istream& is, vector<int>& v){
	 int aux;
	 v.clear();
	 while (is>>aux){
		  v.push_back(aux);
		  if (aux == 'x') break;
	 }
	 if (is.fail()){
		  is.clear();
		  is.ignore(INT_MAX,'\n');
	 }

	 return is;
}

ostream& operator<<(ostream& os, const vector<int>& v){
	 for (int i=0;i<v.size();i++){
		  os << v[i] << ",";
	 }
	 os << endl;
	 return os;
}

int ask_for_positive_integer(string str){

	 int n;

	 cout << str << ": ";
	 cin >> n;

	 while(cin.fail() || n<=0){
		  //clear the error state
		  cin.clear();
		  //clean the buffer
		  cin.ignore(INT_MAX,'\n');

		  cout << "Has introducido un valor incorrecto" << endl;
		  cout << str << ": ";
		  cin >> n;
	 }

	 return n;
}

int main(){

	 vector<int> vector_1;
	 vector<int> vector_2;

	 int size=0;

	 //VECTOR 1 CON OPERADOR DE ENTRADA <<

	 cout << "Introduce los elementos del primer vector separados por espacios. Acaba con una x: ";
	 cin >> vector_1;

	 cout << "Has introducido el vector: ";
	 cout << vector_1;
	 cout << endl;

	 //VECTOR 2 CON FUNCION
	 size = ask_for_positive_integer( "Introduce dimension del vector 2");
	 vector_2.resize(size);
	 cout << "VECTOR 2" << endl;
	 //FILL VECTOR TWO
	 for(unsigned int i=0; i<vector_2.size(); i++){
		  ostringstream buf;
		  buf << "Introduce valor del elemento "<<  i << " del vector 2";
		  int value = ask_for_positive_integer(buf.str());
		  vector_2[i]=value;
	 }

	 cout << "Has introducido el vector: ";
	 cout << vector_2;
	 cout << endl;


	 //SOLVE THE PROBLEM

	 cout << endl << endl << "La solución es: " << endl;
	 for (unsigned int i=0; i<vector_1.size(); i++){
		  int min_diff = INT_MAX;
		  int value=0;
		  //GET THE MINIMUM DIFFERENCE
		  for (unsigned int j=0; j<vector_2.size(); j++){
				if ( min_diff > abs(vector_1[i] - vector_2[j]) ){
					 min_diff = abs(vector_1[i] - vector_2[j]);
				}
		  }

		  //PUT ON SCREEN THE VALUE
		  for (unsigned int j=0; j<vector_2.size(); j++){
				if (min_diff == abs(vector_1[i] - vector_2[j]))
					 cout << i << " --> " << j << endl;
		  }
	 }

	 cout << endl;
	 return 0;

}




