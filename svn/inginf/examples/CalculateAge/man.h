#ifndef MAN_H
#define MAN_H

#include "person.h"

class Man : public Person
{
public:
    Man();

	 /**
		* Calculates the longevity of a man
		* @returns Longevity of the man in years
		*/
	 int calculate_longevity();
};

#endif // MAN_H
