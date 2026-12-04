#include <iostream>
#include <vector>
#include <sstream>
#include <cmath>
#include "AbstractObject.h"
#include "Obj.h"
#include "Translation.h"
#include "Union.h"
#include "Cube.h"
#include "Toroid.h"
#include <typeinfo>
#include "Difference.h"
#include "parts/ServoWheel.h"

using namespace std;

void test1()
{
    Cube c(1,1,1);
    Obj e1;
    Obj e2(Cube(2,2,2));
    Obj e3(c);

    Obj e4=Cube(3,3,3);
    Obj e5=c;

    Obj e6;
    Obj e7(e6);

    Obj e8=Cube(4,4,4);
    Obj e9(e8);

    Obj e10 = e9;


    cout << endl;
    e1.print_ast(0);
    e2.print_ast(0);
    e3.print_ast(0);
    e4.print_ast(0);
    e5.print_ast(0);
    e6.print_ast(0);
    e7.print_ast(0);
    e8.print_ast(0);
    e9.print_ast(0);
    e10.print_ast(0);
    cout << endl;
}

void test2()
{
    Obj e1;
    e1 = Cube(1,1,1);

    Obj e2;
    e2 = e1;

    Cube c(2,2,2);
    Obj e3;
    e3 = c;

    e1.print_ast(0);
    e2.print_ast(0);
    e3.print_ast(0);

    //-- Testing the unlink method...
    //-- there should be no memory leaks
    Obj e4 = Cube(3,3,3);
    e4 = Cube(4,4,4);
    e4 = Cube(5,5,5);
    e4 = Cube(6,6,6);
    Cube c2(7,7,7);
    e4 = c2;

    e4.print_ast(0);

    //-- Testing the copy by ref
    Cube c3(8,8,8);
    c3.set_copy_by_ref(true);
    Obj e5 = c3;
    Obj e6 = c3;

    cout << endl;
    e5.print_ast(0);
    e6.print_ast(0);
    cout << endl;

    c3.size(9,9,9);
    e5.print_ast(0);
    e6.print_ast(0);
    cout << endl;
}

void test3()
{
    Translation t(1,1,1);
    Cube c(2,2,2);
    t.add(c);

    t.print_ast(0);

    Translation t1(1,1,1);
    Translation t2(2,2,2);
    Translation t3(3,3,3);
    Translation t4(4,4,4);
    Cube c1(10,10,10);

    t1.add(c1);
    t2.add(t1);
    t3.add(t2);
    t4.add(t3);

    t4.print_ast(0);

    Obj e = t4;
    e.print_ast(0);

    Translation t5(1,1,1);
    t5.add(Cube(2,2,2));
    t5.print_ast(0);

    Obj e2 = Cube(1,1,1).translate(2,2,2);
    e2.print_ast(0);

    Obj e3 = e2.translate(3,3,3);
    e3.print_ast(0);

    Obj e4;
    e4 = e3.translate(4,4,4);
    e4.print_ast(0);

    e4 = e4.translate(5,5,5);
    e4.print_ast(0);
    e4.gen_scad(0);
}

void test4()
{
    Union u;
    u.add(Cube(1,1,1));
    u.add(Cube(2,2,2));
    Cube c(3,3,3);
    u.add(c);
    u.print_ast(0);

    Obj e = Cube(4,4,4);
    Union u2;

    u2.add(e);
    u2.add(e);
    u2.add(Cube(5,5,5).translate(6,6,6));
    u2.print_ast(0);

    Obj e2 = Union();
    e2.print_ast(0);

    Union u3;
    u3.add(Cube(7,7,7));
    Obj e3;

    e3 = u3;
    e3.print_ast(0);

    //-- translation of Unions
    Union u4;
    u4.add(Cube(8,8,8));
    u4.add(Cube(9,9,9).translate(5,5,5));
    Obj e4;
    e4 = u4.translate(10,10,10);
    e4.print_ast(0);

    //-- Union of unions
    Union u5;
    u5.add(Cube(1,1,1));
    u5.add(Cube(2,2,2));

    Union u6;
    u6.add(u5);
    u6.add(Cube(3,3,3));
    u6.print_ast(0);

    //-- Simplification of union of expresion
    //-- when adding an expresion only the child should be
    //-- added, not the expresion itself.
    Obj e5 = Cube(1,1,1);
    Union u7;
    u7.add(e5);
    u7.print_ast(0);

    Union u8;
    u8.add(Cube(1,1,1));
    Union u9;
    u9.add(u8);
    u9.print_ast(0);

    //-- Testing the simplification in the Union of Unions
    Union u10;
    u10.add(Cube(1,1,1));
    u10.add(Cube(2,2,2));
    u10.add(Cube(3,3,3));

    Union u11;
    u11.add(Cube(4,4,4));
    u11.add(Cube(5,5,5));
    u11.add(Cube(6,6,6));
    u11.add(Cube(7,7,7));

    Union u12;
    u12.add(u10);
    u12.add(u11);

    u12.print_ast(0);
    u12.gen_scad(0);
}

void test5()
{

    //-- Testing the simplifications: unions of unions
    Obj e = Cube(1,1,1) + Cube(2,2,2);
    e.print_ast(0);

    Obj e2 = Cube(3,3,3) + Cube(4,4,4) + Cube(5,5,5);
    e2.print_ast(0);

    Obj e3 = Cube(6,6,6) + (Cube(7,7,7)+Cube(8,8,8));
    e3.print_ast(0);

    Obj e4 = (Cube(9,9,9) + Cube(10,10,10)) + (Cube(11,11,11)+Cube(12,12,12));
    e4.print_ast(0);

    //-- Testing the simplifications: unions of expresions
    Obj e5 = Cube(13,13,13);
    Obj e6 = Cube(14,14,14);
    Obj e7 = e5 + e6;

    e7.print_ast(0);

    Obj e8 = Cube(15,15,15);
    Obj e9 = e8 + Cube(16,16,16);
    Obj e10 = Cube(17,7,7) + e9;

    e9.print_ast(0);
    e10.print_ast(0);

    //-- These unions are not simplified...
    Obj e11 = e9 + e10;
    e11.print_ast(0);

    Cube c1(20,20,20);
    Cube c2(30,30,30);
    Obj e12;
    e12 = c1 + c2;
    e12.print_ast(0);

    //-- It works.. but it is not simplified.. (BUG)
    Obj e13=Cube(1,1,1);

    e13 = e13 + Cube(2,2,2);
    e13 = e13 + Cube(3,3,3);
    e13 = e13 + Cube(4,4,4);

    e13.print_ast(0);

    //-- Testing the different operator + (with const and no const arg)
    Obj e14 = Cube(1,1,1).translate(1,1,1) + Cube(2,2,2);
    Obj e15 = Cube(1,1,1) + Cube(2,2,2).translate(2,2,2);
    Obj e16 = Cube(1,1,1).translate(1,1,1) + Cube(2,2,2).translate(2,2,2);
    e14.print_ast(0);
    e15.print_ast(0);
    e16.print_ast(0);


}

void test6()
{
    Obj e;
    e+=Cube(1,1,1);
    e.print_ast(0);

    e+=Cube(2,2,2);
    e.print_ast(0);

    e+=Cube(3,3,3);
    e.print_ast(0);

    Obj c = Cube(2,2,2);
    e+=c;
    e.print_ast(0);

    e+=c;
    e.print_ast(0);
}

void test7()
{
    //-- Testing the add_to method()
    Obj e;
    Cube(1,1,1).add_to(e);
    e.print_ast(0);

    Obj e2 = Cube(2,2,2);
    Obj e3;
    e2.add_to(e3);
    e3.print_ast(0);

    Union u;
    u.add(Cube(1,1,1));
    u.add(Cube(2,2,2));

    Union u2;
    u.add_to(u2);
    u2.print_ast(0);

    //-- testing the simplification with the + operator
    Obj e4=Cube(4,4,4);
    Obj e5=Cube(5,5,5);
    Obj e6 = e4 + e5;
    e6.print_ast(0);

    Union u3;

    Obj e7 = Cube(7,7,7)+Cube(8,8,8);
    Obj e8 = Cube(8,8,8)+Cube(9,9,9);
    e7.add_to(u3);
    e8.add_to(u3);
    u3.print_ast(0);

    Obj e9 = Cube(9,9,9)+Cube(10,10,10);
    Obj e10 = Cube(10,10,10)+Cube(11,11,11);
    Obj e11 = e9 + e10;

    e11.print_ast(0);

}

void test8()
{
    //-- Testing the simplifications
    Obj e;
    e  = e + Cube(1,1,1);
    e = e + Cube(2,2,2);
    e = e + Cube(3,3,3);
    e.print_ast(0);


    Obj e2 = Cube(4,4,4);
    e2.print_ast(0);
    e = e + e2;
    e.print_ast(0);

    Obj e3;

    e3+=Cube(5,5,5);
    e3.print_ast(0);

    e3+=Cube(6,6,6);
    e3.print_ast(0);

    e3+=Cube(7,7,7);
    e3.print_ast(0);

    Obj e4 = Cube(8,8,8);
    e3+=e4;
    e3.print_ast(0);

}

void test9_arg(Obj& e)
{
    Obj e2;
    e2=e.translate(10,10,10);
    e2.print_ast(0);
}

void test9()
{
    //-- Testing the passing of arguments to a function
    Obj e = Cube(1,1,1) + Cube(2,2,2).translate(2,2,2) + Cube(3,3,3).translate(3,3,3);
    test9_arg(e);
}

Obj test10_ret()
{
    //-- Create an object, that is returned
    Obj e = Cube(40,10,10) + Cube(10,40,10);
    return e;
}

void test10()
{
    //-- Create two objects by callling the test10_ret() function!
    Obj e = test10_ret();
    e.gen_scad();

    Obj e2 = test10_ret().translate(0,0,20) + test10_ret().translate(0,0,-20);
    e2.gen_scad();
}

Obj test11_func()
{
    Obj c = Cube(1,1,1);
    return c;
}

void test11()
{
    //-- BUG: the ast gotten is: EXPR, EXPR, CUBE... It should be EXPR, CUBE
    //--       No simplification is done!
    //-- Fixed in rev. 180!
    Obj s;
    s = test11_func();
    cout << endl;
    s.print_ast(0);

    //-- BUG: There are memory leaks in these operations:
    //-- The simplification is performed correctly, but with memory leaks
    //-- Fixed in rev. 181!
    Obj s2;
    s2+= (Cube(1,1,1) + Cube(2,2,2));

    cout << endl;
    s2.print_ast(0);


}

//-- Recursive object!
//-- Discrette octahedral
Obj recursive_obj(int l, int h)
{
    Obj c = Cube(l,l,h);
    if (l<2)
        return c;
    else
        return c + recursive_obj(l-1,h+1);
}

void test_recursion()
{
    //-- Example on recursion
    //-- A recursive object is created
    Obj s;

    s = recursive_obj(100,1);
    s.gen_scad();

}

/********************************************************/

void prev_test1()
{
    Obj p;

    p.gen_scad();
}

void prev_test2()
{
    Cube c1(10,10,30);
    Cube c2(20,20,20);

    //-- This expresion is just for testing
    //-- It has memory leaks because it is not asigned
    //-- to a variable
    c1.translate(20,0,0).gen_scad();
    c1.gen_scad();
}

void prev_test3()
{
    //-- This is just for testing...
    //-- It also have memory leaks because the operations are not
    //-- assigned to variables
    for (int i=0; i<10; ++i) {
        double h = 5*(i+1);

        Cube c(5,5,h);
        c.translate(6*i,0,h/2.0).gen_scad();
    }

}

void prev_test4()
{
    Cube c1(10,20,30);
    Cube c2(1,2,3);

    Obj e1=c1+c2;
    Obj e2=c2+c1;
    Obj e3;

    e3 = (e1+e2).translate(10,0,0);
    e3.gen_scad();
}

void prev_test5()
{
    int tam=5;
    double l=5;

    vector<Cube> v(tam);

    for (int i=0; i<tam; ++i) {
        double h = 2+2*i;
        v[i].size(l,l,h);
        v[i].gen_scad();
    }

}

void prev_cube_test()
{
    Cube c1(10,10,10);
    c1.gen_scad();

    Cube c2 = c1;   //-- copy constructor. c2 is a copy of c1
    Cube c3(c2);    //-- c3 is a copy of c2

    c1.size(2,2,2);  //-- Change c1
    c1.gen_scad();
    c2.gen_scad();   //-- c2 is not changed
    c3.gen_scad();   //-- c3 is not changed


    Cube c4;           //-- c4 is defined, but not initialiced
    c4 = Cube(5,5,5);  //-- c4 initialization
    c4.gen_scad(0);

    Obj c5;           //-- clone method test
    c5 = c4.clone();

    Obj c6;
    c6 = Cube(6,6,6).clone();

    Obj c7 = c6.clone(); //-- clone method test
    c7.gen_scad(0);
    c6.gen_scad(0);
}

void prev_cube_test2()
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

void prev_expr_test1()
{

    //-- Creation of expresion from primitive constant objects
    Obj e1(Cube(10,10,10));
    Obj e2 = Cube(5,5,20);

    e1.gen_scad(0);
    e2.gen_scad(0);


    //-- Copy constructors
    Cube c(11,11,11);
    Obj e3 = c;    //-- A copy of the cube
    Obj e4 = e3;   //-- A copy of e3
    e4.gen_scad(0);

    c.size(6,6,30); //-- The cube size is changed

    c.gen_scad(0);   //-- It is (obiously) changed
    e3.gen_scad(0);  //-- Not changed
    e4.gen_scad(0);  //-- Not changed


	 //-- Expression asignments!
    Obj e5;
    Cube c2(7,7,7);
    e5 = c2;      //-- From a "variable" cube
    e5.gen_scad(0);


    Obj e6;
    e6 = Cube(8,8,8);  //-- From a const Cube
    e6.gen_scad(0);

    Obj e7;
    e7 = e6;        //-- From another expresion
    e7.gen_scad(0);

    //-- Clone method test
    Obj e8 = Cube(9,9,9);
    Obj e9;
    e9 = e8.clone();
    e9.gen_scad(0);

    Obj e10 = e9.clone();
    e10.gen_scad(0);

}

void prev_expr_test2()
{

    //-- Construction from const args
    Obj e1 = Cube(20,20,2) + Cube(19,19,4);
    e1.gen_scad(0);

    //-- Asignment form const args
    Obj e2;
    e2 = Cube(16,16,6) + Cube(15,15,8);
    e2.gen_scad(0);


	 //-- Expression auto-asignment
    Obj e3;
    e3 = Cube(13,13,10);
    e3 = e3 + Cube(12,12,12);
    e3 = e3 + Cube(11,11,14);
    e3 = e3 + Cube(10,10,16);

    e3.gen_scad(0);

    //-- Operator +=
    Obj e4 = Cube(20,20,5);
    e4 += Cube(15,15,10);

    e4.gen_scad(0);

}

void prev_translation_test2()
{
    //-- translation method test

    //-- Aplication to const cubes
    Obj e = Cube(10,10,10).translate(-30,0,0);
    e.gen_scad(0);

    //-- Translation of expresions
    Obj e1 = Cube(5,5,5);
    Obj e2 = e1.translate(1,0,0);
    e2.gen_scad(0);

    e2=e2.translate(6,0,0);
    e2.gen_scad(0);
}

void prev_memory_leaks_test1()
{
	 //-- Expression from a const object
    Obj e = Cube(1,1,1);
    e.print_ast(0);

	 //-- Expression from a variable object
    Cube c(2,2,2);
    Obj e2 = c;
    e2.print_ast(0);

    //-- By default expresion e2 is created by copying c, so if c is changed
    //-- e2 will not be changed
    c.size(3,3,3);
    e2.print_ast(0);

    //-- The expresion e3 is linked to c instead of copied, because the
    //-- "copied_by_ref" flag is set to true
    c.set_copy_by_ref(true);
    Obj e3 = c;
    e3.print_ast(0);

    //-- If the cube is changed...
    c.size(4,4,4);
    //-- the expresion also change...
    e3.print_ast(0);

    //-- Two expresions linked to the same variable object
    Cube c2(2,2,2);
    c2.set_copy_by_ref(true);
    Obj e4 = c2;
    Obj e5 = c2;
    e5.print_ast(0);

    c2.size(22,22,22);
    e5.print_ast(0);

    //-- Using the operator =  As the asignment is done from a constant cube,
    //-- a copy is always done
    Obj e6;
    e6 = Cube(6,6,6);
    e6.print_ast(0);

    //-- Assignment examples
    Obj e7;
    Cube c3(3,3,3);
    e7 = c3;
    e7.print_ast(0);

    Obj e8 = Cube(8,8,8);
    Obj e9;

    e9 = e8;
    e9.print_ast(2);
}

void prev_memory_leaks_test2()
{
    //-- const + const test
    Obj e2;
    e2 = Cube(1,1,1) + Cube(3,3,3);
    e2.gen_scad(0);


    //-- var + const test
    Obj e3;
    e3 = e2 + Cube(4,4,4);

    //-- const + var test
    Obj e4;
    e4 = Cube(5,5,5) + e3;

    //-- var + var test
    Obj e5;
    e5 = e4 + e3;

    //-- Reasign a value to an expresion
    Obj e6=Cube(3,3,3);
    Cube c = Cube(1,1,1);
    e6 = c + Cube(2,2,2);

    Obj e = Cube(1,1,1);
    e = e + Cube(2,2,2);
    e.print_ast(0);
    e.gen_scad(0);
}

void prev_memory_leaks_test5()
{
    Cube c(1,1,1);

    Obj e = c.translate(2,2,2);
    e.print_ast(0);

    Obj e2 = Cube(2,2,2).translate(3,3,3).translate(4,4,4);
    e2.print_ast(0);

    Obj e3 = Cube(5,5,5).translate(6,6,6).translate(7,7,7).translate(8,8,8);
    e3.print_ast(0);

    Obj e4 = Cube(3,3,3).translate(4,4,4);
    e4.print_ast(0);
}

void prev_memory_leaks_test6()
{
    Obj e;

    e = Cube(0,0,0);
    e.print_ast(0);

    e=Cube(1,1,1);
    e.print_ast(0);



    Obj e2 = Cube(1,1,1);
    e2+=Cube(2,2,2);
    e2.print_ast(0);

    e2+=Cube(3,3,3);
    e2+=Cube(4,4,4);
    e2.print_ast(0);

    Obj e3=Cube(0,0,0);
    e3+=Cube(1,1,1).translate(2,2,2);
    e3+=Cube(3,3,3).translate(4,4,4);
    e3.print_ast(0);

    Obj e4;
    Obj e5;
    e5 = Cube(1,1,1) + e4;
    e5.print_ast(0);

}

void prev_memory_leaks_test7()
{
    Obj e = Translation(3,3,3);
    e.print_ast(0);

    Obj e2 = Cube(1,1,1)+Cube(2,2,2)+Cube(3,3,3);
    Obj e3 = ((Cube(4,4,4)+e2).translate(5,5,5)+e2).translate(6,6,6);
    e3+=e2.translate(7,7,7);
    Obj e4 = (e3.translate(8,8,8) + e2).translate(9,9,9);
    e4.print_ast(0);

}

/*********************************************************/

void user_ex01_cross()
{
    Obj cross = Cube(40,10,10) + Cube(10,40,10);
    cross.gen_scad(0);
}

//-- Example of an object created using a function
//-- Parameterized cross
Obj cross_func(double l, double w, double h)
{
    Obj cross = Cube(l,w,h) + Cube(w,l,h);
    return cross;
}

//-- Example of creating a cross calling to a function
void user_ex02_cross_func()
{
    Obj cross = cross_func(40,10,10);
    cross.gen_scad(0);
}

void user_ex03_cross_func()
{
    Obj cross1 = cross_func(40,10,10);
    Obj cross2 = cross_func(20,5,10).translate(0,0,5);
    Obj myobj = cross1 + cross2;
    myobj.gen_scad(0);
}

void user_ex04_lamppost()
{
    const double height = 50;
    const double width = 10;

    Obj head = Cube(20,20,20);
    Obj lamppost = Cube(width,width,height) + head.translate(0,0,height/2);
    lamppost.gen_scad(0);
}

void user_ex05_table()
{
    const double height=30;
    const double lx=50;
    const double ly=30;
    const double thick=5;

    Obj leg = Cube(5,5,height);
    Obj top = Cube(lx,ly,thick);

    Obj table = top.translate(0,0,height/2)
                 + leg.translate(-lx/2+5,-ly/2+5,0) + leg.translate(-lx/2+5, ly/2-5,0)
                 + leg.translate(lx/2-5, -ly/2+5,0) + leg.translate(lx/2-5, ly/2-5,0);

    //-- Put the table on the xy plane
    Obj my_table = table.translate(0,0,height/2);
    my_table.gen_scad(0);

}

void user_ex06_pyramid()
{
    int tam=10;
    double lmax = 50;
    double hmax = 50;
    double linc = lmax/tam;
    double hinc = hmax/tam;

    Obj e;

    for (int i=0; i<tam; ++i) {
        double l=lmax - i*linc;
        double h=2 + i*hinc;
        e+=Cube(l,l,h);
    }

    e.gen_scad(0);
}

void user_ex07_cross_stack()
{
    double tam=10;
    double lmax=40;
    double hmax=40;
    double linc = lmax/tam;
    double hinc = hmax/tam;

    Obj e;

    for (int i=0; i<tam; ++i) {
        double l=lmax - i*linc;
        double w = 0.2*l;
        double h=2 + i*hinc;
        e += cross_func(l,w,h);
    }

    e.gen_scad(0);
}

void user_ex08_sinusoidal()
{
    Obj s;

    int N=40;  //--- Number of cubes
    double l=4;
    double step=l+1;
    double A=40;

    for (int i=0; i<N; ++i) {
        double h = A*sin((2*M_PI*i)/N -M_PI/2)+A;
        s+=Cube(l,l,h).translate(i*step,0,h/2);
    }

     Obj s2 = s.translate(0,-30,0);
     Obj fig = (s + s2).translate(-step*N/2,0,0);
     fig.gen_scad(0);
}

void user_ex09_env()
{
    const double lx = 120;
    const double ly = 80;
    const double thick = 2;
    const double wall_h = 30;

    Obj floor = Cube(lx,ly,thick);
    Obj wallx = Cube(lx,thick,10);
    Obj wally = Cube(thick,ly,10);

    Obj wall1 = Cube(thick, ly/2,wall_h);
    Obj wall2 = Cube(thick, ly/4,wall_h);
    Obj wall3 = Cube(thick,ly,10);

    Obj env = floor + wallx.translate(0,-ly/2+thick/2,5)
                     + wallx.translate(0,+ly/2-thick/2,5)
                     + wally.translate(-lx/2+thick/2,0,5)
                     + wally.translate(lx/2-thick/2,0,5)
                     + wall1.translate(0,-ly/4,wall_h/2)
                     + wall2.translate(0,ly/2-ly/8,wall_h/2)
                     + wall3.translate(0,0,wall_h);
    env.gen_scad();
}




int main()
{
    AbstractObject::debug_mode();

    //-- Tests for developers
    //test1();
    //test2();
    //test3();
    //test4();
    //test5();
    //test6();
    //test7();
    //test8();
    //test9();
    //test10();
    //test11();
    //test_recursion();

        //-- Test taken from the previous experimental version (0.2)
        //prev_test1();
        //prev_test2();  //-- It has memory leaks (on purpose)
        //prev_test3();  //-- It has memory leaks (on purpose)
        //prev_test4();
        //prev_test5();
        //prev_cube_test();
        //prev_cube_test2();
        //prev_expr_test1();
        //prev_expr_test2();
        //prev_translation_test2();
        //prev_memory_leaks_test1();
        //prev_memory_leaks_test2();
        //prev_memory_leaks_test5();
        //prev_memory_leaks_test6();
        //prev_memory_leaks_test7();



    //------------------ User examples ------------------------
    //-- A simple cross, created by means of a expresion
    //user_ex01_cross();

    //-- The same cross, created by callling a function
    //user_ex02_cross_func();

    //-- Another example on creating objects by calling to functions
    //user_ex03_cross_func();

	 //-- Expression modelling: a lamppost using cubes
    //user_ex04_lamppost();

    //user_ex05_table();
    //user_ex06_pyramid();
    //user_ex07_cross_stack();
    //user_ex08_sinusoidal();
    //user_ex09_env();

    Toroid toro(10,5,20);
    toro.gen_scad();


    /* TODO:
        * Release 0.3:
        -Create the examples: table, room

        * Release 0.4:
        -Clean up the code!: re-implement having in mind the add_to() function
        -BUG: There are two version of add_to. (const and non-const) Try to have only
              one (const)
        -re-think the semantics... Primitive object always copied. Containers
          always linked! PrimitiveObject should have a copy flag (but not containers)
        -Add to all the object an unique id. Used for debugin purposes
        - Start the skeleton of difference to see the common code
          (for adding to MultiObject)

        * Other Releases:
        - Generalize the code of UniObject and Multiobject. Try to implement as much
           as possible in ContainersObject Class (clone, add...)  One posible way of
           doing it is to thing about UniObject as a container with 1 object, but
           the room for that object is not taken in the constructor. It should
           checked with obj.size()
        - Implement the ContainerObject with smart pointer: boost::shared_ptr

    */

    return 0;
}






