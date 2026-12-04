#include "polynomial.h"
#include <iostream>

using namespace std;


Polynomial add(Polynomial uno, Polynomial dos){
	 vector<double> final;

	 int max_grad = uno.size() > dos.size() ? uno.size() : dos.size();

	 for (int i=0;i<max_grad;i++){
		  final.push_back(uno.get_coef(i)+dos.get_coef(i));
	 }

	 Polynomial result(final);

	 return result;
}



int main(void){

	 //let's ask the user to introduce the coefs
	 vector<double> coefs;

	 /**********************/
	 cout << "Introduce el grado del primer polinomio" << endl;
	 int grado;
	 cin >> grado;

	 for (int i=0;i<=grado; i++){
		  float c;
		  cout << "Introduce coef de grado "<< i <<": ";
		  cin >> c;
		  coefs.push_back(c);
	 }

	 Polynomial my_first_poli(coefs);
	 /**********************/

	 coefs.clear();
	 /**********************/
	 cout << "Introduce el grado del segundo polinomio" << endl;
	 cin >> grado;

	 for (int i=0;i<=grado; i++){
		  float c;
		  cout << "Introduce coef de grado "<< i <<": ";
		  cin >> c;
		  coefs.push_back(c);
	 }

	 Polynomial my_second_poli(coefs);
	 /**********************/


	 my_first_poli.print_coefs();
	 my_second_poli.print_coefs();

	 my_first_poli.undef_integral().print_coefs();

	 cout << my_first_poli.def_integral(0,10) << endl;

	 Polynomial the_addition = add(my_first_poli,my_second_poli);

	 the_addition.print_coefs();

	 return 0;
}
