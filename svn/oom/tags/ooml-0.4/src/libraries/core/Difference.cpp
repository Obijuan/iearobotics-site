#include <string>
#include <iostream>
#include "AbstractObject.h"
#include <typeinfo>
#include "Difference.h"
#include "Obj.h"

int Difference::num = 0;

void Difference::add(Difference& u)
{
    debug("Difference::add ");

    for (unsigned int i=0; i<u.obj.size(); ++i) {
        add(*u.obj[i]);
    }

     //-- Remove u if posible...
    if (u.is_dynamic() && u.get_refs()==0)
        delete &u;
}

void Difference::add_to(ContainerObject& c)
{
    stringstream s;
    s << "Difference::add_to() " << typeid(c).name();
    debug(s.str());

    c.add(*this);
}

void Difference::gen_scad(int indent) const
{
    string id = "difference() {";

    MultiObject::gen_scad(id,indent);

	 cout << endl;
    spaces(indent);
	 cout << "} //end difference" << endl;
}

void Difference::print_ast(int indent) const
{
    string id = "DIFFERENCE() ";
    MultiObject::print_ast(id,indent);
}

Difference& Difference::clone() const
{
    debug("Difference: clone!");

    Difference* u = new Difference();
    MultiObject::clone(u);
    return *u;
}

Difference& operator-(const AbstractObject& left, const AbstractObject& right)
{
    //cout << "OPERATOR + (const, const) " << endl;

    Difference* u = new Difference();
    u->set_dynamic(true);

    left.add_to(*u);
    right.add_to(*u);

    return *u;
}

Difference& operator-(AbstractObject& left, AbstractObject& right)
{
    //cout << "OPERATOR + (var, var) " << endl;

    Difference* u = new Difference();
    u->set_dynamic(true);

    left.add_to(*u);
    right.add_to(*u);

    return *u;
}

Difference& operator-(AbstractObject& left, const AbstractObject& right)
{
    //cout << "OPERATOR + (var, const) " << endl;

    Difference* u = new Difference();
    u->set_dynamic(true);

    left.add_to(*u);
    right.add_to(*u);

    return *u;
}

Difference& operator-(const AbstractObject& left, AbstractObject& right)
{
    //cout << "OPERATOR + (var, const) " << endl;

    Difference* u = new Difference();
    u->set_dynamic(true);

    left.add_to(*u);
    right.add_to(*u);

    return *u;
}

