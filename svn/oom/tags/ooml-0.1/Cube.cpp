#include <iostream>
#include "Cube.h"
#include "BaseObject.h"
#include "TranslatedObject.h"

using namespace std;


void ClassCube::gen_scad()
{
    cout << "cube([" << sx << "," << sy << "," << sz << "],center=true);" << endl;
}

void ClassCube::debug()
{
    cout << "Cube: Debug: Size=(" << sx << ", " << sy << ", "
         << sz << ")" << endl;
}

CubeRef Cube(double sx,double sy, double sz)
{
    ClassCube *c = new ClassCube(sx,sy,sz);

    return *c;
}
