#ifndef CONTAINEROBJECT_H_INCLUDED
#define CONTAINEROBJECT_H_INCLUDED

#include <vector>
#include "AbstractObject.h"

using namespace std;

class Obj;
class Union;
class Difference;

class ContainerObject : public AbstractObject
{
public:
    ~ContainerObject();

    virtual void add(const AbstractObject& obj)=0;
    virtual void add(AbstractObject& obj)=0;

    //-- Object of type Obj are added in a different way,
    //-- for optimization purposes
    virtual void add(Obj& e)=0;
    virtual void add(Union& u)=0;
    //virtual void add(Difference& d)=0;

    //-- TODO: This atribute should be protected...
    //-- Objects in the container
    vector<AbstractObject*> obj;

protected:
    //-- Generic method for printing the ast of a ContainerObject
    void print_ast(string id, int indent) const;

    //-- Generic method for generating the openscad code of an UniObject
    void gen_scad(string id, int indent) const;

};



#endif // CONTAINEROBJECT_H_INCLUDED
