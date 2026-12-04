#include <iostream>
#include "UnionObject.h"

using namespace std;

void ClassUnion::gen_scad()
{
    cout << "union() {" << endl;
    cout << " "; left.gen_scad();
    cout << " "; right.gen_scad();
    cout << "}" << endl;
}

BaseObject operator+(BaseObject left, BaseObject right)
{
    ClassBaseObject* r = new ClassUnion(left,right);

    return *r;
}
