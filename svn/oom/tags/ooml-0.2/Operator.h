#ifndef OPERATORS_H_INCLUDED
#define OPERATORS_H_INCLUDED

#include "AbstractObject.h"

class Operator : public AbstractObject
{
    AbstractObject* link();
    virtual AbstractObject& clone() const =0;
};


#endif // OPERATORS_H_INCLUDED
