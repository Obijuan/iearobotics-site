#include <string>
#include <iostream>
#include "AbstractObject.h"
#include <typeinfo>
#include "Union.h"
#include "Obj.h"

int Union::num = 0;

void Union::add(Union& u)
{
    debug("Union::add ");

    for (unsigned int i=0; i<u.obj.size(); ++i) {
        add(*u.obj[i]);
    }

     //-- Remove u if posible...
    if (u.is_dynamic() && u.get_refs()==0)
        delete &u;
}

void Union::add_to(ContainerObject& c)
{
    stringstream s;
    s << "Union::add_to() " << typeid(c).name();
    debug(s.str());

    c.add(*this);
}

void Union::gen_scad(int indent) const
{
    string id = "union() {";

    MultiObject::gen_scad(id,indent);

	 cout << endl;
    spaces(indent);
	 cout << "} //end union" << endl;
}

void Union::print_ast(int indent) const
{
    string id = "UNION() ";
    MultiObject::print_ast(id,indent);
}

Union& Union::clone() const
{
    debug("Union: clone!");

    Union* u = new Union();
    MultiObject::clone(u);
    return *u;
}

Union& operator+(const AbstractObject& left, const AbstractObject& right)
{
    //cout << "OPERATOR + (const, const) " << endl;

    Union* u = new Union();
    u->set_dynamic(true);

    left.add_to(*u);
    right.add_to(*u);

    return *u;
}

Union& operator+(AbstractObject& left, AbstractObject& right)
{
    //cout << "OPERATOR + (var, var) " << endl;

    Union* u = new Union();
    u->set_dynamic(true);

    left.add_to(*u);
    right.add_to(*u);

    return *u;
}

Union& operator+(AbstractObject& left, const AbstractObject& right)
{
    //cout << "OPERATOR + (var, const) " << endl;

    Union* u = new Union();
    u->set_dynamic(true);

    left.add_to(*u);
    right.add_to(*u);

    return *u;
}

Union& operator+(const AbstractObject& left, AbstractObject& right)
{
    //cout << "OPERATOR + (var, const) " << endl;

    Union* u = new Union();
    u->set_dynamic(true);

    left.add_to(*u);
    right.add_to(*u);

    return *u;
}

