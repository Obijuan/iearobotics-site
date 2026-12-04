#include "woman.h"

Woman::Woman()
{
}

int Woman::calculate_longevity(){
	 int longevity;

	 if (smoker){
		  longevity = 60*weight/(height-100);
	 }else{
		  longevity = 70*weight/(height-100);
	 }

	 return longevity;
}
