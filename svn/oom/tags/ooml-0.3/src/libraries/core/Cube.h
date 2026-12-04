#ifndef CUBE_H_INCLUDED
#define CUBE_H_INCLUDED

#include <iostream>
#include "AbstractObject.h"
#include "PrimitiveObject.h"

using namespace std;

class Cube : public PrimitiveObject
{
public:
    Cube() : sx(0), sy(0), sz(0) {}
    Cube(double sx, double sy, double sz) : sx(sx), sy(sy), sz(sz)
      {debug("Cube construct!");}

    void size(double sx, double sy, double sz);
    void gen_scad(int indent=0) const;
    void print_ast(int indent) const;
    Cube& clone() const;

private:
    double sx;
    double sy;
    double sz;
};


#endif // CUBE_H_INCLUDED
