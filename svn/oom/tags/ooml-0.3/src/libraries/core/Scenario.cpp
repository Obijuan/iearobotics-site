#include "Scenario.h"

Scenario::Scenario()
{
    //ctor
}

Scenario::~Scenario()
{
    //dtor
}

void Scenario::add_object(string name, const Obj& object){
    map<string,Obj>::iterator it;
    it=scenario.find(name);
    if (it != scenario.end()){
        cerr << "Object "<< name <<" already exists. This operation will overwirte it" << endl ;
    }
    scenario[name]=object.clone();
}

void Scenario::gen_scad(){
    map<string,Obj>::iterator it;
    for ( it=scenario.begin() ; it != scenario.end(); it++ ){
        cout << "////   " << (*it).first << " Object.  ////" << endl;
        ((*it).second).gen_scad();
        cout << endl;
    }
}
