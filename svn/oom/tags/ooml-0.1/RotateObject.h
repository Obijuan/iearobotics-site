#ifndef ROTATEOBJECT_H_INCLUDED
#define ROTATEOBJECT_H_INCLUDED

#include "BaseObject.h"


class RotateObject : public ClassBaseObject
{

public:
    //-- Constructors
    RotateObject(BaseObject obj, double rx, double ry, double rz)
                    : object(obj),rx(rx),ry(ry),rz(rz) {}

    //-- Generate code for openscad
    virtual void gen_scad();

private:

    //-- Object to rotate
    BaseObject object;

    //-- Translation coordinates
    double rx;
    double ry;
    double rz;
};



#endif // ROTATEOBJECT_H_INCLUDED
