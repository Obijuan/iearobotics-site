#include "polynomial.h"
#include <math.h>
#include <iostream>

Polynomial::Polynomial()
{
}

Polynomial::Polynomial(vector<double>cf){
	 coefs = cf;
}

double Polynomial::value(double x){
	 double px=0;
	 for (unsigned int i=0; i < coefs.size(); i++){
		  px = px + coefs[i]*pow(x,i);
	 }

	 return px;
}


unsigned int Polynomial::size(){
	 return coefs.size();
}

Polynomial Polynomial::undef_integral(){
	 vector<double> new_coefs;

	 for (unsigned int i=0; i < coefs.size(); i++){
		  double aux;
		  aux = (coefs[i] * i) / (i+1);
		  new_coefs.push_back(aux);
	 }

	 Polynomial new_poli(new_coefs);

	 return new_poli;
}

double Polynomial::def_integral(double a, double b){
	 return (undef_integral().value(b) - undef_integral().value(a));
}

void Polynomial::print_coefs(){

	 if (coefs.size()==0) return;

	 for (unsigned int i = coefs.size()-1; i>0;i--){
		  cout << coefs[i] << "x^" << i << " + ";
	 }
	 // zero order coef
	 cout << coefs[0] << endl;
}

double Polynomial::get_coef(int i){
	 if (i>=0 && i<coefs.size()) return coefs[i];
	 else return 0;
}
