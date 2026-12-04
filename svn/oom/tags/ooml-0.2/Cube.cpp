#include <iostream>
#include <iomanip>
#include <vector>
#include "Cube.h"

using namespace std;

Cube::Cube(const Cube& c)
{
    sx=c.sx; sy=c.sy; sz=c.sz;
    debug_cube(3);

    //-- If the object passed has no references... It can be removed...
    if (c.refs()==0) {
        //-- Unless it is a static var... In this case it will be cleant
        //-- by the system... invoking the destructor
        if (c.is_dynamic()) {
            c.freemem();
            delete &c;
        }
    }
}


void Cube::gen_scad(int indent) const
{
    for(int i=0; i<indent; ++i)
        cout << " ";

    cout << fixed << setprecision(2) <<
    "cube([" << sx <<","<< sy << "," << sz <<"],center=true);"<< endl;
}

Cube& Cube::clone() const
{
    Cube* c = new Cube(this->sx, this->sy, this->sz);
    c->set_dynamic(true);
    return *c;
}

Cube& Cube::duplicate() const
{
    return clone();
}

void Cube::size(double sx, double sy, double sz)
{
    this->sx=sx;
    this->sy=sy;
    this->sz=sz;
}

Cube& Cube::operator=(const Cube& e)
{
    //cout << "//Cube: Operator = const" << endl;

    this->sx = e.sx;
    this->sy = e.sy;
    this->sz = e.sz;

    //-- If the object passed has no references... It can be removed...
    if (e.refs()==0) {
        //-- Unless it is a static var... In this case it will be cleant
        //-- by the system... invoking the destructor
        if (e.is_dynamic()) {
            e.freemem();
            delete &e;
        }
    }
    return *this;
}

void Cube::print_ast(int indent) const
{

    cout << "//";

    for(int i=0; i<indent; ++i)
        cout << " ";

    cout << "Cube(" << sx << "," << sy << "," << sz
         << ") [refs:" << refs() << ", "
         << (is_dynamic() ? "Dynamic" : "Static") << ", "
         << (copied_by_ref() ? "Ref." : "Copy")
         << "]" << endl;
}


