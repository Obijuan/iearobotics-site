#include <iostream>
#include "DifferenceObject.h"

using namespace std;

void ClassDifference::gen_scad()
{
    cout << "difference() {" << endl;
    cout << " "; left.gen_scad();
    cout << " "; right.gen_scad();
    cout << "}" << endl;
}

BaseObject operator-(BaseObject left, BaseObject right)
{
    ClassBaseObject* r = new ClassDifference(left,right);

    return *r;
}
