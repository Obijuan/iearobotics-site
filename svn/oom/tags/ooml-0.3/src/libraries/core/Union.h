#ifndef UNION_H_INCLUDED
#define UNION_H_INCLUDED

#include <sstream>

#include "AbstractObject.h"
#include "ContainerObject.h"
#include "MultiObject.h"

using namespace std;


class Union : public MultiObject
{
public:
    Union()
      { id=num; ++num;
        stringstream s;
        s << "//Union: CONSTRUCTOR! (" << id << ")";
        debug(s.str()); }

    ~Union()
      {
          stringstream s;
          s << "Union: DESTRUCTOR! (" << id << ")";
          debug(s.str());}

    //-- These add() methods invoke directly the MultiObject::add()
    void add(const AbstractObject& obj) {MultiObject::add(obj);}
    void add(AbstractObject& obj)       {MultiObject::add(obj);}
    void add(Obj& e)                   {MultiObject::add(e);}
    //void add(Difference& e)             {MultiObject::add(e);}

    //-- These is the exception: when adding Unions to Union object
    //-- only the children are added!
    void add(Union& u);

    void add_to(ContainerObject& c);

    void gen_scad(int indent=0) const;
    void print_ast(int indent=0) const;
    Union& clone() const;

    static int num;

private:
    int id;
};

//-- Operator +

//-- General case
Union& operator+(AbstractObject& left, AbstractObject& right);
Union& operator+(const AbstractObject& left, const AbstractObject& right);
Union& operator+(AbstractObject& left, const AbstractObject& right);
Union& operator+(const AbstractObject& left, AbstractObject& right);


#endif // UNION_H_INCLUDED
