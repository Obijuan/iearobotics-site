#include "BaseObject.h"

#ifndef TRANSLATEDOBJECT_H_INCLUDED
#define TRANSLATEDOBJECT_H_INCLUDED


class TranslatedObject : public ClassBaseObject
{

public:
    //-- Constructors
    TranslatedObject(BaseObject obj, double tx, double ty, double tz)
                    : object(obj),tx(tx),ty(ty),tz(tz) {}

    //-- Generate code for openscad
    virtual void gen_scad();

    //-- Debug
    void debug();

private:

    //-- Object to translate
    BaseObject object;

    //-- Translation coordinates
    double tx;
    double ty;
    double tz;
};



#endif // TRANSLATEDOBJECT_H_INCLUDED
