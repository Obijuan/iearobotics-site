#include <iostream>
#include "RotateObject.h"

using namespace std;


void RotateObject::gen_scad()
{
    cout << "rotate([" << rx << "," << ry << "," << rz << "]) " << endl;
    cout << "  ";
    object.gen_scad();
}

