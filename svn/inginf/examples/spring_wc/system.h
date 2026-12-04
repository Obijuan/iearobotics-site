#ifndef SYSTEM_H
#define SYSTEM_H

#include "drawableoject.h"

class System
{
public:
    System();

	 vector<DrawableObject*> elements;

	 void add(DrawableObject* ele){
		  elements.push_back(ele);
	 }

	 void simulate_step(){
		  for (int i=1;i<elements.size()-1;i+=2){
				//this is a spring
		  }
	 }
};

#endif // SYSTEM_H
