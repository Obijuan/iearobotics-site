#include <components/Cylinder.h>
#include <core/IndentWriter.h>
#include <parts.h>
#include <core.h>
#include <components.h>
#include <core/Union.h>
#include <iostream>
#include <fstream>
#include <core/Math.h>
#include <math.h>
#include <components.h>
#include "core/RotMatrix.h"
#include "core/globalfunctions.h"
using namespace std;

int main(int argc, char **argv)
{
    ofstream os("sandbox.scad");
    IndentWriter writer;

    Component comp = Cube (10,10,10,false);
    comp.addLink(RefSys(10,0,0));
    comp.addLink(RefSys(10,10,0));
    comp.addLink(RefSys(10,10,10));
    comp.addLink(RefSys(10,0,10));
    comp.addLink(RefSys(0,10,10));
    comp.addLink(RefSys(0,0,10));
    comp.addLink(RefSys(0,0,0));
    comp.addLink(RefSys(0,10,0));

    for (int i=0; i< comp.getLinks().size(); i++){
        Component sphere = Sphere(2).color(1,0,0);
        comp.attach(i,sphere);
    }

    writer << comp;
    os << writer ;
    os.close();
}
