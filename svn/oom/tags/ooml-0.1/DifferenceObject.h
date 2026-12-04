#ifndef DIFFERENCEOBJECT_H_INCLUDED
#define DIFFERENCEOBJECT_H_INCLUDED

#include "BaseObject.h"

class ClassDifference : public ClassBaseObject
{
public:
    //-- Constructors
    ClassDifference(BaseObject lo, BaseObject ro)
                    : left(lo),right(ro) {};

    //-- Generate code for openscad
    virtual void gen_scad();

private:
    BaseObject left;
    BaseObject right;

};

BaseObject operator-(BaseObject left, BaseObject right);

#endif // DIFFERENCEOBJECT_H_INCLUDED
