#include <iostream>

using namespace std;

int main()
{

	 cout << "I am going to print the even numbers from 0 to 10" << endl;

	 // Loop form i=0 to i=10;
	 for (int i = 0; i<=10 ; i++){
		  //if i mod 2 == 0 means it is an even number
		  if ( i%2 == 0 ){
				cout << i << ", ";
		  }
	 }

	 //new line
	 cout << endl;


	 cout << "Now tell me, up to what number do you want to know the odd numbers?:" ;
	 int limit; //<! The number limit
	 cin >> limit;

	 int i = 0;
	 while (i <= limit){
		  if ( i%2 != 0 ){
				cout << i << ", ";
		  }
		  i++; //< Increment i by 1
	 }

	 //new line
	 cout << endl;

	 return 0;
}
