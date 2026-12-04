#include <iostream>
#include <cstdlib>

using namespace std;

int main()
{
	 int number; //<! a Number.
	 int aux; //<! An auxiliary variable

	 cout << "Enter a number: ";
	 cin >> number;

	 aux = number;
	 cout << "This is number++: " << aux++ << endl;

	 aux = number;
	 cout << "This is ++number: " << ++aux << endl;

	 int aux2;
	 aux2 = number;
	 aux = aux2++;
	 cout << "This is aux = number++: " << aux << endl;

	 aux2 = number;
	 aux = ++aux2;
	 cout << "This is aux = ++number: " << aux << endl;


	 return 0;
}
