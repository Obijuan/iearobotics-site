#include <iostream>
#include "BaseObject.h"
#include "TranslatedObject.h"
#include "RotateObject.h"
#include "ColorObject.h"

using namespace std;

void ClassBaseObject::test()
{
    cout << "BaseObject: Test!" << endl;
}

void ClassBaseObject::gen_scad()
{
    cout << "BaseObject: GEN_SCAD" << endl;
}


BaseObject ClassBaseObject::translate(double tx, double ty, double tz)
{
    ClassBaseObject* t = new TranslatedObject(*this,tx,ty,tz);
    return *t;
}

BaseObject ClassBaseObject::rotate(double rx, double ry, double rz)
{
    ClassBaseObject* t = new RotateObject(*this,rx,ry,rz);
    return *t;
}

BaseObject ClassBaseObject::color(double r, double g, double b)
{
    ClassBaseObject* t = new ColorObject(*this,r,g,b);
    return *t;
}

