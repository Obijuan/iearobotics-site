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

	 cout <<"Hello "<< my_name << "\n";
	 cout << " How old are you?\n";

	 //Read the user age.
	 cin >> age ;
	 cout <<"Hello "<< my_name << ". " << age << " is not too much\n";


	 return 0;
}
