#include "classes.h"

using namespace std;

void Base::say_hello(){
	 cout << "hello, I am the Base" << endl;
}

void Descendant1::say_hello(){
	 cout << "hello, I am descendant 1"  << endl;
}

void Descendant2::say_hello(){
	 cout << "hello, I am descendant 2" << endl;
}
