#include <iostream>

using namespace std;

int main()
{
	 // Declaration of variables.
	 string my_name; //<! User Name
	 int age; //<! User age


	 cout << "Enter your name: ";

	 //Read the user name
	 cin >> my_name;

	 cout << " How old are you " << my_name <<"?\n";

	 //Read the user age.
	 cin >> age ;

	 if (age > 30){
		  cout << "You don't look like so old" << endl;
	 }else{
		  cout << "Quite young, in fact" << endl;
	 }


	 return 0;
}
