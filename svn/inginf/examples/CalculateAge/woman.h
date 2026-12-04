#ifndef WOMAN_H
#define WOMAN_H

#include "person.h"

class Woman : public Person
{
public:
    Woman();

	 /**
		* Calculates the longevity of a woman
		* @returns Longevity of the man in years
		*/
	 int calculate_longevity();
};

#endif // WOMAN_H
