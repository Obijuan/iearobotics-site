#include "man.h"

Man::Man()
{

}

int Man::calculate_longevity(){
	 int longevity;

	 if (smoker){
		  longevity = 65*weight/(height-90);
	 }else{
		  longevity = 80*weight/(height-90);
	 }

	 return longevity;
}
