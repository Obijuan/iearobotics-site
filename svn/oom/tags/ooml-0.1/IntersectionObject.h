#ifndef INTERSECTIONOBJECT_H_INCLUDED
#define INTERSECTIONOBJECT_H_INCLUDED

#include "BaseObject.h"

class ClassIntersection : public ClassBaseObject
{
public:
    //-- Constructors
    ClassIntersection(BaseObject lo, BaseObject ro)
                    : left(lo),right(ro) {};

    //-- Generate code for openscad
    virtual void gen_scad();

private:
    BaseObject left;
    BaseObject right;

};

BaseObject operator*(BaseObject left, BaseObject right);

#endif // INTERSECTIONOBJECT_H_INCLUDED
