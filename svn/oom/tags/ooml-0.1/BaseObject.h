#ifndef BASEOBJECT_H_INCLUDED
#define BASEOBJECT_H_INCLUDED

class ClassBaseObject;

typedef ClassBaseObject& BaseObject;

//-- Base class for all the physical objects
class ClassBaseObject
{
public:

    //-- Testing purposes
    void test();

    //-- Generate the code for openscad
    //-- This methods depends on the object, for that reason
    //-- it is  virtual
    virtual void gen_scad();

    BaseObject color(double r, double g, double b);
    BaseObject translate(double tx, double ty, double tz);
    BaseObject rotate(double rx, double ry, double rz);


};




#endif // BASEOBJECT_H_INCLUDED
