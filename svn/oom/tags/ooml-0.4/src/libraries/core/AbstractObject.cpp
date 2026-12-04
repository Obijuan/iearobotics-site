#include <iostream>
#include <typeinfo>
#include <sstream>
#include "AbstractObject.h"
#include "ContainerObject.h"
#include "Translation.h"
#include "Rotation.h"
#include "Color.h"
#include "Cube.h"
#include "Obj.h"

using namespace std;

bool AbstractObject::debug_flag=false;

AbstractObject& AbstractObject::translate(double tx, double ty, double tz)
{
    stringstream s;
    s << "AbstractObject::Translate! " << typeid(*this).name();
    debug(s.str());

    Translation* t = new Translation(tx,ty,tz);
    t->set_dynamic(true);
    t->add(*this);

    return *t;
}

AbstractObject& AbstractObject::rotate(double ax, double ay, double az)
{
    stringstream s;
    s << "AbstractObject::Rotate! " << typeid(*this).name();
    debug(s.str());

    Rotation* t = new Rotation(ax,ay,az);
    t->set_dynamic(true);
    t->add(*this);

    return *t;
}

AbstractObject& AbstractObject::color(double r, double g, double b)
{
	 stringstream s;
	 s << "AbstractObject::Color! " << typeid(*this).name();
	 debug(s.str());

	 Color* t = new Color(r,g,b);
	 t->set_dynamic(true);
	 t->add(*this);

	 return *t;
}



void AbstractObject::add_to(ContainerObject& c)
{
    stringstream s;
    s << "AbstractObject::add_to " << typeid(c).name();
    debug(s.str());

    c.add(*this);
}

void AbstractObject::add_to(ContainerObject& c) const
{
    stringstream s;
    s << "AbstractObject::add_to (const)" << typeid(c).name() << endl;
    debug(s.str());

    c.add(*this);
}

void AbstractObject::dec_refs()
{
    if (_nrefs<=0) {
        cout << "//AbstractObject: ERROR! refs counter: " << _nrefs << endl;
        return;
    }

    _nrefs -= 1;
}

void AbstractObject::spaces(int indent)
{
    for (int i=0; i<indent; ++i)
        cout << " ";
}

void AbstractObject::print_properties() const
{
    cout << " --- [Refs:" << _nrefs << ", ";
    cout << (_dynamic ? "Dynamic" : "Static") << ", ";
    cout << (_copy_by_ref ? "Ref" : "Copy") << "]" << endl;
}

