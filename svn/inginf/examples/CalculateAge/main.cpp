
#include <iostream>

#include "man.h"
#include "woman.h"


using namespace std;

int main()
{
	 cout << "Introduce your height in centimeters: ";
	 int h;
	 cin >> h;

	 cout << "Introduce your weight in kilograms: ";
	 int w;
	 cin >> w;

	 bool s;
	 char smoke;
	 cout << "Do you smoke? (y) yes, (n) no.";
	 cin >> smoke;

	 if (smoke == 'y') s = true;
	 else s = false;

	 char gender;
	 cout << "Are you a man or a woman? (m) man, (w) woman: ";
	 cin >> gender;

	 switch(gender){
	 case 'w':
	 case 'W': {
				Woman wom;
				wom.set_height(h);
				wom.set_weight(w);
				wom.person_smokes(s);

				cout << "Your estimated longevity is " << wom.calculate_longevity() << endl;

		  }
		  break;
	 case 'M':
	 case 'm':
		  {
				Man man;
				man.set_height(h);
				man.set_weight(w);
				man.person_smokes(s);

				cout << "Your estimated longevity is " << man.calculate_longevity() << endl;

		  }
		  break;
	 default:
		  cout << "That's not woman nor man"<< endl;
	 }

	 return 0;

}
