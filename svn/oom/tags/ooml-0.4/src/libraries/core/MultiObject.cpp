#include <iostream>
#include "MultiObject.h"
#include "Obj.h"

using namespace std;

MultiObject::~MultiObject()
{
    debug("MultiObject destructor!");
}

void MultiObject::add(Obj& e)
{
    debug("MultiObject::add (EXPR)!");

    if (e.obj[0]) {
      add(*e.obj[0]);
      if (e.is_dynamic() && e.get_refs()==0)
        delete &e;
    }
}

void MultiObject::add(const AbstractObject& obj)
{
    debug("MultiObject::add const! ");

    //-- The object added only can be a copy
    AbstractObject* add_object = &obj.clone();

    //-- Link the object
    add_object->inc_refs();
    this->obj.push_back(add_object);
}

void MultiObject::add(AbstractObject& obj)
{
    debug("MultiObject::add! ");

     //-- Get the object to be added: A copy or a direct link
    AbstractObject* add_object;
    if (obj.is_copy_by_ref())
        add_object = &obj;
    else {
        add_object = &(obj.clone());

        //-- Only if it is dynamic, it can be cleant
        if (obj.is_dynamic() && obj.get_refs()==0)
            delete &obj;
    }

    //-- Link the object
    add_object->inc_refs();
    this->obj.push_back(add_object);
}


void MultiObject::clone(MultiObject* m) const
{
    m->set_dynamic(true);
    for (unsigned int i=0; i<this->obj.size(); ++i) {
        if (this->obj[i]) {
            m->obj.push_back(&(this->obj[i]->clone()));
            m->obj[i]->inc_refs();
        }
        else m->obj[i]=NULL;
    }
}

