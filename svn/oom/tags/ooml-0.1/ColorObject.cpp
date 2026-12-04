#include <iostream>
#include "ColorObject.h"

using namespace std;


void ColorObject::gen_scad()
{
    cout << "color([" << r << "," << g << "," << b << "]) " << endl;
    cout << "  ";
    object.gen_scad();
}

