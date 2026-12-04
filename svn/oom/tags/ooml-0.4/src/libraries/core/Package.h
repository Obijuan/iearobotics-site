#ifndef OOM_PACKAGE_H
#define OOM_PACKAGE_H

#include "../core/oom.h"
#include <map>

class Package : public PrimitiveObject, public map<string,Obj> {
public:
	 /**
		*Default Constructor
		*/
	 Package();
	 /**
		*Default Destructor
		*/
	 ~Package(){}

	 virtual void gen_scad(int t=0) const {
		  map<string,Obj>::const_iterator it;
		  for ( it=begin() ; it != end(); it++ ){
				cout << "/** Begin " << (*it).first << "**/"<<endl;
				((*it).second).gen_scad();
				cout << "/** End " << (*it).first << "**/"<<endl;
		  }
	 }


protected:
	/**
	 * Function that generates the Package according to the used paramters
	 */
	 virtual void gen_package() = 0;

};

#endif //OOM_CASTORWHEEL_H
