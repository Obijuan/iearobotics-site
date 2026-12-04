#include <iostream>
#include <iomanip>
#include "AbstractObject.h"
#include "Expr.h"
#include "Union.h"

using namespace std;

Expr::Expr(AbstractObject& obj)
{
     //cout << "//Expr: Constructor" << endl;

     //-- Depending on the obj's state, it will be cloned or linked
    if (obj.copied_by_ref())
        this->obj=obj.link();
    else {
        this->obj=&obj.clone();

        //-- If the object passed has no references... It can be removed...
        if (obj.refs()==0) {
          //-- Unless it is a static var... In this case it will be cleant
          //-- by the systems... invoking the destructor
          if (obj.is_dynamic()) {
            obj.freemem();
            delete &obj;
          }
        }

    }

    //-- The obj have a new reference pointing to it.
    this->obj->inc_refs();
}

Expr::Expr(const AbstractObject& obj)
{
    //cout << "//Expr: Constructor const" << endl;

    //-- Const objects are always cloned!
    this->obj=&obj.clone();

    //-- The obj have a new reference pointing to it.
    this->obj->inc_refs();
}

Expr::Expr(Expr& e)
{
    //cout << "//Expr const 2" << endl;

    //-- Const objects are always cloned!
    this->obj=&e.clone();

    //-- The obj have a new reference pointing to it.
    this->obj->inc_refs();
}


Expr& Expr::operator=(Expr& e)
{
    //cout << "//Expr Operator= 2" << endl;

     //-- Depending on the obj's state, it will be cloned or linked
    if (e.copied_by_ref())
        this->obj=e.link();
    else
        this->obj=&e.clone();

    //-- The obj have a new reference pointing to it.
    this->obj->inc_refs();

    return *this;

}


Expr& Expr::operator=(AbstractObject& obj)
{
    //cout << "//Expr: Operator =" << endl;

    //-- The current expresion should be free
    if (this->obj!=NULL) {
        freemem();
    }

     //-- Depending on the obj's state, it will be cloned or linked
    if (obj.copied_by_ref())
        this->obj=&obj;
    else {
        this->obj=&obj.clone();

        //-- If the object passed has no references... It can be removed...
        if (obj.refs()==0) {
          //-- Unless it is a static var... In this case it will be cleant
          //-- by the systems... invoking the destructor
          if (obj.is_dynamic()) {
            obj.freemem();
            delete &obj;
          }
        }
    }

    //-- The obj have a new reference pointing to it.
    this->obj->inc_refs();

    return *this;
}


Expr& Expr::operator=(const AbstractObject& obj)
{
    //cout << "//Expr: Operator = const" << endl;

    //-- The current expresion should be free (if any)
    if (this->obj!=NULL) {
        freemem();
    }

    //-- Const objects are always cloned!
    this->obj = &obj.clone();
    //-- If the object passed has no references... It can be removed...
    if (obj.refs()==0) {
        //-- Unless it is a static var... In this case it will be cleant
        //-- by the system... invoking the destructor
        if (obj.is_dynamic()) {
            obj.freemem();
            delete &obj;
        }
    }

    //-- There is a new pointer to the obj object
    this->obj->inc_refs();

    //-- Return the current object
    return *this;
}


Expr& Expr::operator+=(const AbstractObject& o)
{
    //cout << "//Expr: Operator += " << endl;
    AbstractObject* temp = this->obj;
    if (temp) temp->dec_refs();

   if (obj) {
      Union* u = new Union(*temp,o);
      u->set_dynamic(true);
      this->obj=u;
      u->inc_refs();
    }
    else {
        *this=o;
   }

    return *this;

}



void Expr::gen_scad(int indent) const
{
    for(int i=0; i<indent; ++i)
        cout << " ";

    if (obj) {
        cout << fixed << setprecision(2)
             << "//-- Expresion " << endl;
        obj->gen_scad(indent + 2);
    }
    else cerr << "//Expr: NULL Pointer!" << endl;
}

AbstractObject& Expr::clone() const
{
    //cout << "//Expr: clone!" << endl;
    Expr* e = new Expr();
    e->set_dynamic(true);

    if (this->obj) {
        e->obj = &(this->obj->clone());
        e->obj->inc_refs();
    }
    else e->obj=NULL;



    return *e;

}

AbstractObject& Expr::duplicate() const
{
    Expr* e = new Expr();
    if (this->obj) e->obj = this->obj;
    else e->obj=NULL;

    e->set_dynamic(true);
    e->obj->inc_refs();

    return *e;
}

void Expr::freemem() const
{
    if (obj==NULL) {
        cout << "//Expr: freemem: NULL obj!" << endl;
        return;
    }

    //cout << "//Expr destructor " << (is_dynamic() ? "(true)" : "(false)")
    //     << ": freemem: " << (obj->is_dynamic() ? "true" : "false") << endl;

    obj->dec_refs();  //-- This object will not point anymore... so decrement the refs.
    if (obj->refs()>=1) return;  //-- If there are still more references... do nothing

    //-- Free the object... but only if it was an object created dynamically!
    if (obj->is_dynamic()) {
        obj->freemem();
        delete obj;
    }
}

AbstractObject* Expr::link()
{
    return obj;
}

Expr::~Expr()
{
    freemem();
}

void Expr::print_ast(int indent) const
{
    cout << "//";

    for(int i=0; i<indent; ++i)
        cout << " ";

    cout << "EXPRESION: [refs:" << refs() << ", "
         << (is_dynamic() ? "Dynamic" : "Static") << ", "
         << (copied_by_ref() ? "Ref." : "Copy")
         << "]" << endl;

    if (obj)
        obj->print_ast(indent+2);
}



