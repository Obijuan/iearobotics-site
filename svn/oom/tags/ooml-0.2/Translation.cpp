#include <iostream>
#include <iomanip>
#include "Translation.h"
#include "Cube.h"

using namespace std;

Translation::Translation(const AbstractObject& obj,
                          double tx, double ty, double tz)
{
    //cout << "//Translation constructor const" << endl;

    //-- Const objects are always cloned!
    this->obj=&obj.clone();
    this->tx = tx;
    this->ty = ty;
    this->tz = tz;

    //-- The obj have a new reference pointing to it.
    this->obj->inc_refs();
}

Translation::Translation(AbstractObject& obj,
                         double tx, double ty, double tz)
{
    //cout << "//Translation constructor var: ("
    //     << tx << "," << ty << "," << tz << ")" << endl;

    //-- Depending on the obj's state, it will be cloned or linked
    if (obj.copied_by_ref())
        this->obj=&obj;
    else {
        this->obj=&obj.clone();

        //-- Check if the object is a candidate to be removed
        if (obj.refs()==0) {
            //-- it can be removed... but only if it was dinamically created
            if (obj.is_dynamic()) {
                obj.freemem();  //-- Check its children
                delete(&obj);
            }
        }
    }

    //-- The obj have a new reference pointing to it.
    this->obj->inc_refs();

    //-- Set the translation
    this->tx=tx;
    this->ty=ty;
    this->tz=tz;
}

Translation::Translation(const Translation& t)
{
    //cout << "//-- Translation copy constructor!!!!" << endl;

    //-- Depending on the obj's state, it will be cloned or linked
    if (t.copied_by_ref())
        this->obj=t.obj;
    else {
        this->obj=&(t.obj->clone());

        //-- Check if the translation t is a candidate for removing
        if (t.refs()==0) {
            //-- It will be removed only if it has been dynamically created
            if (t.is_dynamic()) {
                //t.freemem();
                delete(&t);
            }
        }

    }

    //-- The obj have a new reference pointing to it.
    this->obj->inc_refs();

    //-- Set the translation
    this->tx=t.tx;
    this->ty=t.ty;
    this->tz=t.tz;
}

Translation::~Translation()
{
    freemem();
}

Translation& Translation::operator=(const Translation& t)
{
    //cout << "//Translation operator = const " << endl;

    this->tx=t.tx;
    this->ty=t.ty;
    this->tz=t.tz;

    //-- The current expresion should be free (if any)
    if (this->obj!=NULL) {
        freemem();
    }

    if (t.obj) {
      //-- Const objects are always cloned!
      this->obj = &t.obj->clone();
      //-- There is a new pointer to the obj object
      this->obj->inc_refs();
    }
    else
        this->obj=NULL;


    //-- If the object passed has no references... It can be removed...
    if (t.refs()==0) {
        //-- Unless it is a static var... In this case it will be cleant
        //-- by the system... invoking the destructor
        if (t.is_dynamic()) {
            t.freemem();
            delete &t;
        }
    }



    //-- Return the current object
    return *this;
}

Translation& Translation::clone() const
{
    //cout << "//-- Translation Clone!" << endl;
    Translation* t = new Translation();
    t->tx = tx;
    t->ty = ty;
    t->tz = tz;
    t->obj = &(obj->clone());

    //-- The new translation is dynamic
    t->set_dynamic(true);

    //-- There is a new pointer referencing obj
    t->obj->inc_refs();

    return *t;
}

Translation& Translation::duplicate() const
{
    Translation* t = new Translation();
    t->tx = tx;
    t->ty = ty;
    t->tz = tz;
    t->obj = obj;

    //-- The new translation is dynamic
    t->set_dynamic(true);

    //-- There is a new pointer referencing obj
    t->obj->inc_refs();

    return *t;
}


void Translation::gen_scad(int indent) const
{
    for(int i=0; i<indent; ++i)
        cout << " ";

    cout << fixed << setprecision(2);
    cout << "translate([" << tx << "," << ty << "," << tz <<"]) "  << endl;
    cout << "  ";
    obj->gen_scad(indent + 2);
}

void Translation::freemem() const
{
    if (obj==NULL) {
        cout << "//Translation: freemem: NULL obj!" << endl;
        return;
    }

    // cout << "//Translation destructor " << (is_dynamic() ? "(true)" : "(false)")
     //    << ": freemem: " << (obj->is_dynamic() ? "true" : "false") << endl;

    obj->dec_refs();  //-- This object will not point anymore... so decrement the refs.
    if (obj->refs()>=1) return;  //-- If there are still more references... do nothing

    //-- Free the object... but only if it was an object created dynamically!
    if (obj->is_dynamic()) {
        obj->freemem();
        delete obj;
    }

}


void Translation::print_ast(int indent) const
{
    cout << "//";

    for(int i=0; i<indent; ++i)
        cout << " ";

    cout << "Translation(" << tx << "," << ty << "," << tz
         << ") [refs:" << refs() << ", "
         << (is_dynamic() ? "Dynamic" : "Static") << ", "
         << (copied_by_ref() ? "Ref." : "Copy")
         << "]" << endl;

     if (obj)
        obj->print_ast(indent+2);
}

