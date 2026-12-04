#include "Scenario.h"

Scenario::Scenario()
{
    //ctor
}

Scenario::~Scenario()
{
    //dtor
}


void Scenario::gen_scad() const {
	 map<string,Obj>::const_iterator it;
	 for ( it=begin() ; it != end(); it++ ){
		  cout << "/** Begin " << (*it).first << "**/"<<endl;
        ((*it).second).gen_scad();
		  cout << "/** End " << (*it).first << "**/"<<endl;
    }
}
