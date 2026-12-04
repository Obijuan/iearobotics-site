#ifndef CUBE_H_INCLUDED
#define CUBE_H_INCLUDED
#include <iostream>
#include "PrimitiveObject.h"

using namespace std;

class Cube : public PrimitiveObject
{
public:
    Cube(double sx, double sy, double sz): sx(sx), sy(sy), sz(sz) {}
    Cube(): sx(0),sy(0),sz(0) {}  //-- Default constructor
    Cube(const Cube& c);

    ~Cube() {}

    void gen_scad(int) const;
    Cube& clone() const;
    Cube& duplicate() const;

    Cube& operator=(const Cube& e);

    void size(double sx, double sy, double sz);
    void print_ast(int ident) const;

private:
    double sx;
    double sy;
    double sz;

    void debug_cube(int num) { cout << "//Cube: Constructor " << num << endl;}

};


#endif // CUBE_H_INCLUDED
