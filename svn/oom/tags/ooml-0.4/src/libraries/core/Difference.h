#ifndef DIFFERENCE_H_INCLUDED
#define DIFFERENCE_H_INCLUDED

#include <sstream>

#include "AbstractObject.h"
#include "ContainerObject.h"
#include "MultiObject.h"
#include "Union.h"

using namespace std;


class Difference : public MultiObject
{
public:
    Difference()
      { id=num; ++num;
        stringstream s;
        s << "//Difference: CONSTRUCTOR! (" << id << ")";
        debug(s.str()); }

    ~Difference()
      {
          stringstream s;
          s << "Difference: DESTRUCTOR! (" << id << ")";
          debug(s.str());}

    //-- These add() methods invoke directly the MultiObject::add()
    void add(const AbstractObject& obj) {MultiObject::add(obj);}
    void add(AbstractObject& obj)       {MultiObject::add(obj);}
    void add(Obj& e)                   {MultiObject::add(e);}
    void add (Union& u)						 {MultiObject::add(u);}
    //-- These is the exception: when adding Differences to Difference object
    //-- only the children are added!
    void add(Difference& d);

    void add_to(ContainerObject& c);

    void gen_scad(int indent=0) const;
    void print_ast(int indent=0) const;
    Difference& clone() const;

    static int num;

private:
    int id;
};

//-- Operator +

//-- General case
Difference& operator-(AbstractObject& left, AbstractObject& right);
Difference& operator-(const AbstractObject& left, const AbstractObject& right);
Difference& operator-(AbstractObject& left, const AbstractObject& right);
Difference& operator-(const AbstractObject& left, AbstractObject& right);


#endif // UNION_H_INCLUDED
