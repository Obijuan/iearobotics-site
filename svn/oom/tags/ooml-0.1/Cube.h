#include "BaseObject.h"
#include "TranslatedObject.h"

#ifndef CUBE_H_INCLUDED
#define CUBE_H_INCLUDED

class ClassCube : public ClassBaseObject
{


public:
    //-- Constructors
    ClassCube(double sx, double sy, double sz) : sx(sx),sy(sy),sz(sz) {}
    ClassCube() : sx(0),sy(0),sz(0) {}

    //-- Generate code for openscad
    virtual void gen_scad();

    //-- Debug
    void debug();

private:
    //-- Cube size
    double sx;
    double sy;
    double sz;


};

typedef ClassCube& CubeRef;
CubeRef Cube(double sx,double sy, double sz);



#endif // CUBE_H_INCLUDED
