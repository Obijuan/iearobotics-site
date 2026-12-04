#ifndef PERSON_H
#define PERSON_H

class Person
{
public:
	 Person();

	 //Person functions

	 /**
		* Sets the person weight
		* @param a The person weight in kg
		*/
	 void set_weight(int a);

	 /**
		* Sets the person height
		* @param a The person height in cm
		*/
	 void set_height(int a);

	 /**
		* Sets if the person smokes
		* @param a Does the person smoke?
		*/
	 void person_smokes(bool a);

protected:
	 // Person Attributes.
	 int height; //<! person height in years;
	 int weight; //<! person weight in kg;
	 bool smoker; //<! does the person smokes
};


#endif // PERSON_H
