#include <string>
#include <iostream>
#include "AbstractObject.h"
#include <typeinfo>
#include "Intersection.h"
#include "Obj.h"

int Intersection::num = 0;

void Intersection::add(Intersection& u)
{
    debug("Intersection::add ");

    for (unsigned int i=0; i<u.obj.size(); ++i) {
        add(*u.obj[i]);
    }

     //** Remove u if posible...
    if (u.is_dynamic() && u.get_refs()==0)
        delete &u;
}

void Intersection::add_to(ContainerObject& c)
{
    stringstream s;
    s << "Intersection::add_to() " << typeid(c).name();
    debug(s.str());

    c.add(*this);
}

void Intersection::gen_scad(int indent) const
{
    string id = "intersection() {";

    MultiObject::gen_scad(id,indent);
	 cout << endl;
    spaces(indent);
	 cout<< "} //end intersencion" << endl;
}

void Intersection::print_ast(int indent) const
{
    string id = "INTERSECTION() ";
    MultiObject::print_ast(id,indent);
}

Intersection& Intersection::clone() const
{
    debug("Intersection: clone!");

    Intersection* u = new Intersection();
    MultiObject::clone(u);
    return *u;
}

Intersection& operator*(const AbstractObject& left, const AbstractObject& right)
{
    //cout << "OPERATOR + (const, const) " << endl;

    Intersection* u = new Intersection();
    u->set_dynamic(true);

    left.add_to(*u);
    right.add_to(*u);

    return *u;
}

Intersection& operator*(AbstractObject& left, AbstractObject& right)
{
    //cout << "OPERATOR + (var, var) " << endl;

    Intersection* u = new Intersection();
    u->set_dynamic(true);

    left.add_to(*u);
    right.add_to(*u);

    return *u;
}

Intersection& operator*(AbstractObject& left, const AbstractObject& right)
{
    //cout << "OPERATOR + (var, const) " << endl;

    Intersection* u = new Intersection();
    u->set_dynamic(true);

    left.add_to(*u);
    right.add_to(*u);

    return *u;
}

Intersection& operator*(const AbstractObject& left, AbstractObject& right)
{
    //cout << "OPERATOR + (var, const) " << endl;

    Intersection* u = new Intersection();
    u->set_dynamic(true);

    left.add_to(*u);
    right.add_to(*u);

    return *u;
}

