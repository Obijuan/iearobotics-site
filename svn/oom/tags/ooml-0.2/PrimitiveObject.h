#ifndef PRIMITIVEOBJECT_H_INCLUDED
#define PRIMITIVEOBJECT_H_INCLUDED

#include <iostream>
#include "AbstractObject.h"

using namespace std;

class PrimitiveObject : public AbstractObject
{
public:
    PrimitiveObject* link();
    virtual PrimitiveObject& clone() const =0;
    void freemem() const {}
};


#endif // PRIMITIVEOBJECT_H_INCLUDED
