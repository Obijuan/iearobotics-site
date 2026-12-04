#include <iostream>
#include "TranslatedObject.h"

using namespace std;


void TranslatedObject::gen_scad()
{
    cout << "translate([" << tx << "," << ty << "," << tz << "]) " << endl;
    cout << "  ";
    object.gen_scad();
}

void TranslatedObject::debug()
{
    cout << "Translate!: Coordinates=(" << tx << ", " << ty << ", "
         << tz << ")" << endl;
}

