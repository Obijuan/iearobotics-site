#include <iostream>
#include <vector>
#include <cmath>
#include "Expr.h"
#include "Cube.h"
#include "Translation.h"
#include "Union.h"

using namespace std;

void test1()
{
    Expr p;

    p.gen_scad(0);
}

void test2()
{
    Cube c1(10,10,30);
    Cube c2(20,20,20);

    //-- This expresion is just for testing
    //-- It has memory leaks because it is not asigned
    //-- to a variable
    c1.translate(20,0,0).gen_scad(0);

    c1.gen_scad(0);

}

void test3()
{
    //-- This is just for testing...
    //-- It also have memory leaks because the operations are not
    //-- assigned to variables
    for (int i=0; i<10; ++i) {
        double h = 5*(i+1);

        Cube c(5,5,h);
        c.translate(6*i,0,h/2.0).gen_scad(0);
    }

}

void test4()
{
    Cube c1(10,20,30);
    Cube c2(1,2,3);

    Expr e1=c1+c2;
    Expr e2=c2+c1;
    Expr e3;

    e3 = (e1+e2).translate(10,0,0);

    e3.gen_scad(0);
}

void test5()
{
    int tam=1;
    double l=5;

    vector<Cube> v(tam);

    for (int i=0; i<tam; ++i) {
        double h = 2+2*i;
        v[i].size(l,l,h);
        v[i].gen_scad(0);
    }

}

void cube_test()
{
    Cube c1(10,10,10);
    c1.gen_scad(0);

    Cube c2 = c1;   //-- copy constructor. c2 is a copy of c1
    Cube c3(c2);    //-- c3 is a copy of c2

    c1.size(2,2,2);  //-- Change c1
    c1.gen_scad(0);
    c2.gen_scad(0);   //-- c2 is not changed
    c3.gen_scad(0);   //-- c3 is not changed

    Cube c4;           //-- c4 is defined, but not initialiced
    c4 = Cube(5,5,5);  //-- c4 initialization
    c4.gen_scad(0);

    Cube c5;           //-- clone method test
    c5 = c4.clone();

    Cube c6;
    c6 = Cube(6,6,6).clone();

    Cube c7 = c6.clone(); //-- clone method test
    c7.gen_scad(0);
    c6.gen_scad(0);

}

void cube_test2()
{
    //-- Vector test

    int tam=10;
    double lmax=30;
    double hmax=50;
    double linc = lmax/tam;
    double hinc = hmax/tam;

    //-- Create a vector of cubes, with diferent sizes
    vector<Cube> v(tam);
    for (int i=0; i<tam; ++i) {
        double l = lmax - linc*i;
        double h = hinc*(i+1);
        v[i]=Cube(l,l,h);
    }

    //-- Generate the openscad code to check that the cubes
    //-- have been really stored
    for (int i=0; i<tam; ++i) {
        v[i].gen_scad(0);
    }
}

void expr_test1()
{

    //-- Creation of expresion from primitive constant objects
    Expr e1(Cube(10,10,10));
    Expr e2 = Cube(5,5,20);

    e1.gen_scad(0);
    e2.gen_scad(0);

    //-- Copy constructors
    Cube c(11,11,11);
    Expr e3 = c;    //-- A copy of the cube
    Expr e4 = e3;   //-- A copy of e3
    e4.gen_scad(0);

    c.size(6,6,30); //-- The cube size is changed

    c.gen_scad(0);   //-- It is (obiously) changed
    e3.gen_scad(0);  //-- Not changed
    e4.gen_scad(0);  //-- Not changed

    //-- Expresion asignments!
    Expr e5;
    Cube c2(7,7,7);
    e5 = c2;      //-- From a "variable" cube
    e5.gen_scad(0);

    Expr e6;
    e6 = Cube(8,8,8);  //-- From a const Cube
    e6.gen_scad(0);

    Expr e7;
    e7 = e6;        //-- From another expresion
    e7.gen_scad(0);

    //-- Clone method test
    Expr e8 = Cube(9,9,9);
    Expr e9;
    e9 = e8.clone();
    e9.gen_scad(0);

    Expr e10 = e9.clone();
    e10.gen_scad(0);
}

void expr_test2()
{

    //-- Construction from const args
    Expr e1 = Cube(20,20,2) + Cube(19,19,4);
    e1.gen_scad(0);

    //-- Asignment form const args
    Expr e2;
    e2 = Cube(16,16,6) + Cube(15,15,8);
    e2.gen_scad(0);

    //-- Expresion auto-asignment
    Expr e3;
    e3 = Cube(13,13,10);
    e3 = e3 + Cube(12,12,12);
    e3 = e3 + Cube(11,11,14);
    e3 = e3 + Cube(10,10,16);

    e3.gen_scad(0);

    //-- Operator +=
    Expr e4 = Cube(20,20,5);
    e4 += Cube(15,15,10);

    e4.gen_scad(0);
}



void translation_test1()
{
    //--Create the tranlated object from a const primite
    Translation t1(Cube(10,10,10),10,0,0);
    t1.gen_scad(0);

    Translation t2 = t1;
    t2.gen_scad(0);

    Translation t3;
    t3 = Translation(Cube(5,5,5),5,0,0);
    t3.gen_scad(0);

    //-- clone() method test
    Cube c(1,1,1);
    Translation t4(c,2,2,2);
    t4.gen_scad(0);

    Translation t5 = t4.clone();
    t5.gen_scad(0);

    c.size(9,9,9);
    t4.gen_scad(0);
    t5.gen_scad(0);
}

void translation_test2()
{
    //-- translation method test

    //-- Aplication to const cubes
    Expr e = Cube(10,10,10).translate(-30,0,0);
    e.gen_scad(0);

    //-- Translation of expresions
    Expr e1 = Cube(5,5,5);
    Expr e2 = e1.translate(1,0,0);
    e2.gen_scad(0);

    e2=e2.translate(6,0,0);
    e2.gen_scad(0);
}

void memory_leaks_test1()
{
    //-- Expresion from a const object
    Expr e = Cube(1,1,1);
    e.print_ast(0);

    //-- Expresion from a variable object
    Cube c(2,2,2);
    Expr e2 = c;
    e2.print_ast(0);

    //-- By default expresion e2 is created by copying c, so if c is changed
    //-- e2 will not be changed
    c.size(3,3,3);
    e2.print_ast(0);

    //-- The expresion e3 is linked to c instead of copied, because the
    //-- "copied_by_ref" flag is set to true
    c.set_copy_by_ref(true);
    Expr e3 = c;
    e3.print_ast(0);

    //-- If the cube is changed...
    c.size(4,4,4);
    //-- the expresion also change...
    e3.print_ast(0);

    //-- Two expresions linked to the same variable object
    Cube c2(2,2,2);
    c2.set_copy_by_ref(true);
    Expr e4 = c2;
    Expr e5 = c2;
    e5.print_ast(0);

    c2.size(22,22,22);
    e5.print_ast(0);

    //-- Using the operator =  As the asignment is done from a constant cube,
    //-- a copy is always done
    Expr e6;
    e6 = Cube(6,6,6);
    e6.print_ast(0);

    //-- Assignment examples
    Expr e7;
    Cube c3(3,3,3);
    e7 = c3;
    e7.print_ast(0);

    Expr e8 = Cube(8,8,8);
    Expr e9;

    e9 = e8;
    e9.print_ast(2);

}

void memory_leaks_test2()
{
    //-- const + const test
    Expr e2;
    e2 = Cube(1,1,1) + Cube(3,3,3);
    e2.gen_scad(0);


    //-- var + const test
    Expr e3;
    e3 = e2 + Cube(4,4,4);

    //-- const + var test
    Expr e4;
    e4 = Cube(5,5,5) + e3;

    //-- var + var test
    Expr e5;
    e5 = e4 + e3;

    //-- Reasign a value to an expresion
    Expr e6=Cube(3,3,3);
    Cube c = Cube(1,1,1);
    e6 = c + Cube(2,2,2);

    Expr e = Cube(1,1,1);
    e = e + Cube(2,2,2);
    e.print_ast(0);
    e.gen_scad(0);


}

void memory_leaks_test3()
{
    //-- Define a tranlation on a constant cube
    Translation t(Cube(1,1,1),1,1,1);

    //-- Creates three copies of a cube, with different translations
    Cube c(2,2,2);
    Translation t2(c,2,2,2);
    Translation t3(c,2,2,2);
    Translation t4(c,3,3,3);
    t4.print_ast(0);

    //-- Ghange the cube's size.... translations are applied to
    //-- previous cubes...
    c.size(1,1,1);
    t4.print_ast(0);

    //-- Creates three translations... linked to the same cube!
    c.set_copy_by_ref(true);
    Translation t5(c,2,2,2);
    Translation t6(c,2,2,2);
    Translation t7(c,3,3,3);
    t7.print_ast(0);

    //-- If the cube's size is changed, the three translations will be chagned!
    c.size(2,2,2);
    t7.print_ast(0);


    Expr e = Translation(Cube(1,1,1),1,1,1);
    e.print_ast(0);


    Expr e2 = Translation(Translation(Cube(1,1,1),2,2,2),3,3,3);
    e2.print_ast(0);

    Expr e3 = Translation(c,5,5,5);
    e3.print_ast(0);

    Expr e4 = Translation(e3,6,6,6);
    e4.print_ast(0);

    Expr e5 = Translation(e4,7,7,7);
    e5.print_ast(0);
    e5.gen_scad(0);
}

void memory_leaks_test4()
{
    Union u(Cube(1,1,1),Cube(2,2,2));
    Expr e = Union(Cube(1,1,1),Cube(2,2,2));
    Expr e2 = Union(Union(Cube(1,1,1),Cube(2,2,2)), Cube(3,3,3));

    Cube c1(1,1,1);
    Cube c2(2,2,2);
    Expr e3 = Union(c1,c2);

    Cube c3(3,3,3);
    Union u2(Cube(4,4,4),c3);

    Union u3(c1,Cube(2,2,2));

    Cube c4(8,8,8);
    Union u4(c4,c4);
    u4.print_ast(0);

    c4.set_copy_by_ref(true);
    Union u5(c4,c4);
    u5.print_ast(0);

    c4.size(9,9,9);
    u5.print_ast(0);
}

void memory_leaks_test5()
{
    Cube c(1,1,1);

    Expr e = c.translate(2,2,2);
    e.print_ast(0);

    Expr e2 = Cube(2,2,2).translate(3,3,3).translate(4,4,4);
    e2.print_ast(0);

    Expr e3 = Cube(5,5,5).translate(6,6,6).translate(7,7,7).translate(8,8,8);
    e3.print_ast(0);

    Translation t1 = Translation(Cube(1,1,1),1,1,1);
    Translation t2 = t1;
    t2.print_ast(0);

    t1.set_copy_by_ref(true);
    Translation t3 = t1;
    t3.print_ast(0);

    Translation t4=Cube(1,1,1).translate(2,2,2);
    t4.print_ast(0);

    Expr e4 = Cube(3,3,3).translate(4,4,4);
    e4.print_ast(0);

}

void memory_leaks_test6()
{
    Expr e;

    e = Cube(0,0,0);
    e.print_ast(0);

    e=Cube(1,1,1);
    e.print_ast(0);

    Expr e2 = Cube(1,1,1);
    e2+=Cube(2,2,2);
    e2.print_ast(0);

    e2+=Cube(3,3,3);
    e2+=Cube(4,4,4);
    e2.print_ast(0);

    Expr e3=Cube(0,0,0);
    e3+=Cube(1,1,1).translate(2,2,2);
    e3+=Cube(3,3,3).translate(4,4,4);
    e3.print_ast(0);

    Expr e4;
    Expr e5;
    e5 = Cube(1,1,1) + e4;
    e5.print_ast(0);
}

void memory_leaks_test7()
{
    Cube c(2,2,2);
    Translation t3(c+Cube(3,3,3),3,3,3);
    Expr e = t3;
    e.print_ast(0);

    Expr e2 = Cube(1,1,1)+Cube(2,2,2)+Cube(3,3,3);
    Expr e3 = ((Cube(4,4,4)+e2).translate(5,5,5)+e2).translate(6,6,6);
    e3+=e2.translate(7,7,7);
    Expr e4 = (e3.translate(8,8,8) + e2).translate(9,9,9);
    e4.print_ast(0);
}




void test1_cross()
{
    Expr cross = Cube(40,10,10) + Cube(10,40,10);
    cross.gen_scad(0);
}

void test2_lamppost()
{
    const double height = 50;
    const double width = 10;

    Expr head = Cube(20,20,20);
    Expr lamppost = Cube(width,width,height) + head.translate(0,0,height/2);
    lamppost.gen_scad(0);
}

void test3_table()
{
    const double height=30;
    const double lx=50;
    const double ly=30;
    const double thick=5;

    Expr leg = Cube(5,5,height);
    Expr top = Cube(lx,ly,thick);

    Expr table = top.translate(0,0,height/2)
                 + leg.translate(-lx/2+5,-ly/2+5,0) + leg.translate(-lx/2+5, ly/2-5,0)
                 + leg.translate(lx/2-5, -ly/2+5,0) + leg.translate(lx/2-5, ly/2-5,0);

    //-- Put the table on the xy plane
    Expr my_table = table.translate(0,0,height/2);
    my_table.gen_scad(0);

}

void test4_pyramid()
{
    int tam=10;
    double lmax = 50;
    double hmax = 50;
    double linc = lmax/tam;
    double hinc = hmax/tam;

    Expr e;

    for (int i=0; i<tam; ++i) {
        double l=lmax - i*linc;
        double h=2 + i*hinc;
        e+=Cube(l,l,h);
    }

    e.gen_scad(0);
}

void test5_cross_stack()
{
    double tam=10;
    double lmax=40;
    double hmax=40;
    double linc = lmax/tam;
    double hinc = hmax/tam;

    Expr e;

    for (int i=0; i<tam; ++i) {
        double l=lmax - i*linc;
        double w = 0.2*l;
        double h=2 + i*hinc;
        e += Cube(l,w,h) + Cube(w,l,h);
    }

    e.gen_scad(0);
}

void test6_sinusoidal()
{
    Expr s;

    int N=40;  //--- Number of cubes
    double l=4;
    double step=l+1;
    double A=40;

    for (int i=0; i<N; ++i) {
        double h = A*sin((2*M_PI*i)/N -M_PI/2)+A;
        s+=Cube(l,l,h).translate(i*step,0,h/2);
    }

     //s.gen_scad();
     Expr s2 = s.translate(0,-30,0);
     Expr fig = (s + s2).translate(-step*N/2,0,0);
     fig.gen_scad(0);
}

void test7_env()
{
    const double lx = 120;
    const double ly = 80;
    const double thick = 2;
    const double wall_h = 30;

    Expr floor = Cube(lx,ly,thick);
    Expr wallx = Cube(lx,thick,10);
    Expr wally = Cube(thick,ly,10);

    Expr wall1 = Cube(thick, ly/2,wall_h);
    Expr wall2 = Cube(thick, ly/4,wall_h);
    Expr wall3 = Cube(thick,ly,10);

    Expr env = floor + wallx.translate(0,-ly/2+thick/2,5)
                     + wallx.translate(0,+ly/2-thick/2,5)
                     + wally.translate(-lx/2+thick/2,0,5)
                     + wally.translate(lx/2-thick/2,0,5)
                     + wall1.translate(0,-ly/4,wall_h/2)
                     + wall2.translate(0,ly/2-ly/8,wall_h/2)
                     + wall3.translate(0,0,wall_h);
    env.gen_scad(0);
}

int main()
{
    //---------------------------
    //-- Test for developers
    //---------------------------
    //memory_leaks_test1();  //-- OK
    //memory_leaks_test2();  //-- OK
    //memory_leaks_test3();  //-- OK
    //memory_leaks_test4();  //-- OK
    //memory_leaks_test5();  //-- OK
    //memory_leaks_test6();  //-- OK
    //memory_leaks_test7();  //-- OK
    //test1();    //-- OK
    //test2();    //-- It has memory leaks (on pourpose)
    //test3();    //-- It has memory leaks (on pourpose)
    //test4();    //-- OK
    //test5();    //-- OK
    //cube_test();  //-- OK
    //cube_test2();  //--OK
    //expr_test1();  //-- OK
    //expr_test2();  //-- OK
    //translation_test1();  //-- OK
    //translation_test2();  //-- OK

    //--------------------------
    //-- Examples for USERs
    //--------------------------

    //test1_cross();
    //test2_lamppost();
    //test3_table();
    //test4_pyramid();
    //test5_cross_stack();
    //test6_sinusoidal();
    test7_env();




/* TODO:

   * Class Expr:  Factoring out the code: there are a lot of
                  methods doing the same thing

   * Simplifications when linking to an Expr expresion (it may cause
        memory leaks, so it should be implemented carefully)

*/

    return 0;
}

