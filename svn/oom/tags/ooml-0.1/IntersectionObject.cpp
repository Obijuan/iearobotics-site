#include <iostream>
#include "IntersectionObject.h"

using namespace std;

void ClassIntersection::gen_scad()
{
    cout << "intersection() {" << endl;
    cout << " "; left.gen_scad();
    cout << " "; right.gen_scad();
    cout << "}" << endl;
}

BaseObject operator*(BaseObject left, BaseObject right)
{
    ClassBaseObject* r = new ClassIntersection(left,right);

    return *r;
}
