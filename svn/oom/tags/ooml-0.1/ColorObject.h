#ifndef COLOROBJECT_H_INCLUDED
#define COLOROBJECT_H_INCLUDED

#include "BaseObject.h"

class ColorObject : public ClassBaseObject
{

public:
    //-- Constructors
    ColorObject(BaseObject obj, double r, double g, double b)
                    : object(obj),r(r),g(g),b(b) {}

    //-- Generate code for openscad
    virtual void gen_scad();

private:

    //-- Object to rotate
    BaseObject object;

    //-- Translation coordinates
    double r;
    double g;
    double b;
};

#endif // COLOROBJECT_H_INCLUDED
