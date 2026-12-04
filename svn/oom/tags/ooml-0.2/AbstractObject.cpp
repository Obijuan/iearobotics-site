#include "AbstractObject.h"
#include "Translation.h"
#include <typeinfo>
#include <iostream>

Translation& AbstractObject::translate(double tx, double ty, double tz)
{
    Translation* t = new Translation(*this,tx,ty,tz);
    t->set_dynamic(true);

    return *t;
}

bool AbstractObject::is_dynamic() const
{
    return dynamic_flag;
}

void AbstractObject::set_dynamic(bool flag)
{
    dynamic_flag = flag;
}

int AbstractObject::refs() const
{
    return _refs;
}

void AbstractObject::inc_refs()
{
    ++_refs;
}

void AbstractObject::dec_refs()
{
    if (_refs<=0) {
        cout << "//AbstractObject: ERROR! refs counter: " << _refs << endl;
        return;
    }

    _refs -= 1;
}

void AbstractObject::debug() const
{
    cout << "//-- DEBUG:" << endl;
    cout << "//--   Type: " << (dynamic_flag ? "Dynamic" : "Static") << endl;
    cout << "//--   Ref count: " << _refs << endl;
}

