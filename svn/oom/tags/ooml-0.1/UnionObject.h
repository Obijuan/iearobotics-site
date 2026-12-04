#ifndef UNIONOBJECT_H_INCLUDED
#define UNIONOBJECT_H_INCLUDED

#include "BaseObject.h"

class ClassUnion : public ClassBaseObject
{
public:
    //-- Constructors
    ClassUnion(BaseObject lo, BaseObject ro)
                    : left(lo),right(ro) {};

    //-- Generate code for openscad
    virtual void gen_scad();

private:
    BaseObject left;
    BaseObject right;

};

BaseObject operator+(BaseObject left, BaseObject right);

#endif // UNIONOBJECT_H_INCLUDED
