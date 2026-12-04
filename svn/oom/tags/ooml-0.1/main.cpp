#include <iostream>
#include <vector>
#include "Cube.h"
#include "BaseObject.h"
#include "TranslatedObject.h"
#include "UnionObject.h"
#include "DifferenceObject.h"
#include "Sphere.h"
#include "Wheel.h"
#include "IntersectionObject.h"

using namespace std;

void test1()
{
    BaseObject a = Cube(1,1,1);
    BaseObject b = Cube(2,2,2);
    BaseObject d = a + b;
    BaseObject test = d + Cube(3,3,3) + Cube(5,5,5);

    BaseObject c = Cube(10,10,10).translate(7,7,7);


    a.gen_scad();
    b.gen_scad();
    d.gen_scad();
    test.gen_scad();
    c.gen_scad();
}

void test2()
{
    BaseObject head=Cube(10,10,10);
    BaseObject stick=Cube(2,2,40);
    BaseObject object =stick.translate(0,0,20) + head.translate(0,0,40);

    object.translate(10,10,0).gen_scad();
}

void test3()
{
   vector<ClassCube*> v(5);

    for (int i=0; i<v.size(); ++i) {
        v[i]=new ClassCube(5,5,i*5+5);
        v[i]->translate(i*6,0,(i*5+5)/2).gen_scad();
    }

}

void test4()
{
    //-- Create a cross in the xy plane
    const double h=10;
    const double l=50;

    BaseObject c1 = Cube(l,h,h);
    BaseObject cross = (c1 + c1.rotate(0,90,0)).rotate(90,0,0);

    cross.gen_scad();


}

void test5()
{
    //-- Create a cross in the xy plane
    const double r=10;
    const double s=50;

    BaseObject s1 = Sphere(r,s);
    s1.gen_scad();
}


void test6()
{
    //-- Create a cross in the xy plane
    const double l=10;
    const double r=6;
    const double s=50;

    BaseObject c1 = Cube(l,l,l);
    BaseObject s1 = Sphere(r,s);
    BaseObject cross = (s1 - c1.rotate(0,90,0)).rotate(90,0,0);
    cross.gen_scad();
}

void test7()
{
	//-- Create a cylinder
	BaseObject c=Cylinder(30,7,6,100);
	c.gen_scad();

}

void test8()
{
    //-- Example on how to design a simple wheel
    BaseObject armazon =Cylinder(5,15,15,100);
    BaseObject hole = Cylinder(5.5,3,3,100);
    BaseObject rueda = armazon - hole;

    rueda.gen_scad();

}


void test9()
{
    const double l=10;
    const double r=6;
    const double s=50;

    BaseObject c1 = Cube(l,l,l);
    BaseObject s1 = Sphere(r,s);
    BaseObject cross = (s1 * c1.rotate(0,90,0)).rotate(90,0,0);
    cross.gen_scad();

}

int main()
{

   //test1();
    //test2();
    //test3();
    //test4();
    //test5 ();
    //test6();
    //test7();

    //-- test8

    //test8();

    //-- Example of a wheel based on the class wheel
	//BaseObject miRueda=Wheel(15,10,5,100);
	//miRueda.gen_scad();

    test9();

    return 0;
}



