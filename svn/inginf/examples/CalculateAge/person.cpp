#include "person.h"

Person::Person(){
	 smoker = false;
	 weight = 1;
	 height = 1;
}

void Person::person_smokes(bool a){
	 smoker = a;
}

void Person::set_weight(int a){
	 if (a < 1){
		  weight = 1;
	 }else{
		  weight = a;
	 }
}

void Person::set_height(int a){
	 if (a < 1){
		  height = 1;
	 }else{
		  height = a;
	 }
}
