/**
 * @author[creator] Raul Perula
 * @date Nov 19, 2011
 */

#include <iostream>
#include <fstream>
#include "../../libraries/core.h"
#include "../../libraries/parts.h"

using namespace std;

int main()
{
    // Parameters:
    // * heightV
    // * heightH
    // * width
    // * depth
    // * num_holes
    Obj example1 = LSupport(20, 20);
    Obj example2 = LSupport(20, 30, 20, 15);
    Obj example3 = LSupport(30, 20, 30, 10, 6);
    Obj example4 = LSupport(50, 20, 10, 20, 4, true);
    Obj example5 = LSupport(20, 50, 10, 20, 4, true);
    Obj example6 = LSupport(20, 20, 10, 20, 4, true);

    ofstream file("lsupport.scad");

    file << example1.translate(100, 0, 0).gen_scad() << endl;
    file << example2.translate(50, 0, 0).gen_scad() << endl;
    file << example3.translate(0, 0, 0).gen_scad() << endl;
    file << example4.translate(-50, 0, 0).gen_scad() << endl;
    file << example5.translate(-100, 0, 0).gen_scad() << endl;
    file << example6.translate(-150, 0, 0).gen_scad() << endl;
    file.close();

    return 0;
}
