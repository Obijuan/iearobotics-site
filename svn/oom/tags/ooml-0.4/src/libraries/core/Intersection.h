#ifndef INTERSECTION_H_INCLUDED
#define INTERSECTION_H_INCLUDED

#include <sstream>

#include "AbstractObject.h"
#include "ContainerObject.h"
#include "MultiObject.h"
#include "Union.h"

using namespace std;


class Intersection : public MultiObject
{
public:
    Intersection()
      { id=num; ++num;
        stringstream s;
        s << "//Intersection: CONSTRUCTOR! (" << id << ")";
        debug(s.str()); }

    ~Intersection()
      {
          stringstream s;
          s << "Intersection: DESTRUCTOR! (" << id << ")";
          debug(s.str());}

    //** These add() methods invoke directly the MultiObject::add()
    void add(const AbstractObject& obj) {MultiObject::add(obj);}
    void add(AbstractObject& obj)       {MultiObject::add(obj);}
    void add(Obj& e)                   {MultiObject::add(e);}
    void add (Union& u)						 {MultiObject::add(u);}
    //** These is the exception: when adding Intersections to Intersection object
    //** only the children are added!
    void add(Intersection& d);

    void add_to(ContainerObject& c);

    void gen_scad(int indent=0) const;
    void print_ast(int indent=0) const;
    Intersection& clone() const;

    static int num;

private:
    int id;
};

//** Operator +

//** General case
Intersection& operator*(AbstractObject& left, AbstractObject& right);
Intersection& operator*(const AbstractObject& left, const AbstractObject& right);
Intersection& operator*(AbstractObject& left, const AbstractObject& right);
Intersection& operator*(const AbstractObject& left, AbstractObject& right);


#endif // UNION_H_INCLUDED
