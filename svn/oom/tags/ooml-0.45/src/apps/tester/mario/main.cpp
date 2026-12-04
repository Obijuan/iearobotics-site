#include "../../libraries/core/oom.h"
#include "../../libraries/core/Toroid.h"
#include "../libraries/parts/ServoWheel.h"
#include "../libraries/parts/Batteryholder.h"
#include "../libraries/parts/SimpleWheel.h"


Obj Part1()
{
    Obj pieza, pieza2, cubo2, terminacion;
    Cube cubo1(52,4,10);
    Cube cubo_aux(30,4,10);
    Cube cubo3(44,4,20);


    Cylinder cilindro(1.5,10);
    Cylinder cilindro2(2.5,4);
    cilindro2.num_faces(6);
    pieza2 = cilindro + cilindro2;

    Cylinder cilindro3(5,4);
    Cube cubo4(8,12,8);
    terminacion = cilindro3 - cubo4.translate(-4,0,0);
    terminacion = terminacion.rotate(0,-90,0).rotate(-90,0,0);

    cubo2 = cubo_aux - pieza2.rotate(90,0,0).translate(6.5,1,0) - pieza2.rotate(90,0,0).translate(-2.5,1,0);
    cubo2 = cubo2.rotate(0,0,-90).translate(-24,15,0);

    pieza = cubo1 + cubo2 + cubo2.rotate(180,0,-180).translate(0,0,0) + cubo3.translate(0,0,-5) + terminacion.translate(24,30,0) + terminacion.translate(-24,30,0);
    pieza = pieza.translate(0,2,15);
    return pieza;
}


Obj Part2()
{
    Obj pieza, pieza2, cubo2, cubo3, cubo4;
    Cube cubo1(54,23,4), cubo2_aux(27,23,4), cubo3_aux(54,27,3), cubo4_aux(44,20,4);
    Cylinder cilindro_aux(8,8);


    Cylinder cilindro(1.5,14);
    Cylinder cilindro2(2.5,4);
    cilindro2.num_faces(6);
    pieza2 = cilindro + cilindro2;

    cubo4 = cubo4_aux - pieza2.translate(14.5,-4.5,1) - pieza2.translate(-14.5,-4.5,1);
    cubo2 = cubo2_aux - pieza2.translate(6,-8,1) - pieza2.translate(-6,-8,1);
    cubo3 = cubo3_aux - cilindro_aux.translate(12,-1,0) - cilindro_aux.translate(-12,-1,0) - pieza2.translate(-19.5,-10.5,5) - pieza2.translate(3.5,-10.5,5) - pieza2.translate(-3.5,8.5,5) - pieza2.translate(19.5,8.5,5);

    pieza = cubo1 + cubo4.translate(0,-12.5,0) + cubo2.rotate(0,-90,0).translate(25,0,13.5) + cubo2.rotate(0,90,0).translate(-25,0,13.5) + cubo3.rotate(-90,0,0).translate(0,10,13.5);
    pieza = pieza.translate(0,0,2);
    return pieza;
}


Obj Part3()
{
    Obj pieza, pieza2, cubo2, cubo3;
    Cube cubo1(45,36,3), cubo2_aux(36,10,4.5), cubo3_aux(30,30,30), cubo4_aux(50,50,50);


    Cylinder cilindro(1.5,14);
    Cylinder cilindro2(2.5,4);
    cilindro2.num_faces(6);
    pieza2 = cilindro + cilindro2;

    cubo2 = cubo1.translate(0,2,0) - cubo3_aux.rotate(0,0,45).translate(0,20.2,0) - cubo4_aux.translate(0,42,0);
    cubo3 = cubo2_aux - pieza2.translate(11.5,0,1) - pieza2.translate(2.5,0,1);

    pieza = cubo2 + cubo3.rotate(0,-90,0).translate(20.25,12,16.5) + cubo3.rotate(180,-90,0).translate(-20.25,12,16.5);
    pieza = pieza.translate(0,0,1.5);
    return pieza;
}


Obj Part4()
{
    Obj pieza, cubo2;
    Cube cubo1(21,14,3), cubo2_aux(18,13,3);

    Cylinder cilindro(1.5,14);

    cubo2 = cubo2_aux - cilindro.translate(6.5,0,0);

    pieza = cubo2.rotate(0,-90,90).translate(-4,5.5,7.5) + (cubo1 - cilindro.translate(4.5,0,0)) + cubo2.rotate(0,-90,90).translate(-4,-5.5,7.5);
    pieza = pieza.translate(0,0,1.5);
    return pieza;
}




Obj Part5()
{
    Obj pieza, pieza2, pieza3, pieza4, cubo3;
    Cube cubo1(36,10,4), cubo2_aux(22,10,4), cubo_aux(40,20,8);
    Cylinder cilindro_ppal(18, 4);


    Cylinder cilindro(1.5,14);
    Cylinder cilindro2(2.5,4);
    cilindro2.num_faces(6);
    pieza2 = cilindro + cilindro2;

    pieza3 = cilindro_ppal - cubo_aux.translate(0,10,0);
    pieza4 = cubo1 + pieza3.translate(0,-2,0) - cilindro.translate(0,-16.5,0);
    cubo3 = cubo2_aux - pieza2.rotate(0,0,90).translate(4.5,0,1) - pieza2.rotate(0,0,90).translate(-4.5,0,1);

    pieza = pieza4 + cubo3.rotate(0,-90,0).translate(16,0,0)+ cubo3.rotate(0,90,0).translate(-16,0,0);
    pieza = pieza.translate(0,0,2);
    return pieza;
}


int main(){

    Toroid toroid(28,3,80);
    Toroid toroid2(9,2,50);


    Obj part1 = Part1();
    Obj part2 = Part2();
    Obj part3 = Part3();
    Obj part4 = Part4();
    Obj part5 = Part5();
    BatteryHolder part7(4,2);
    ServoWheel servowheel(28,4,4.5,10.5,2);
    Obj part8 = (servowheel-toroid).translate(0,0,2.25);
    SimpleWheel simplewheel(9,1.25,6.5);
    Obj part10 = (simplewheel-toroid2).translate(0,0,3.25);

    Scenario scenario;
    scenario["part1"] =  part1.rotate(-90,0,90).translate(0,0,20);
    scenario["part2"] = part2.rotate(180,0,90).translate(53,0,20);
    scenario["part3"] = part3.rotate(0,0,90).translate(-3,0,-20);
    scenario["part4"] = part4.rotate(0,180,180).translate(-35,0,2.5);
    scenario["part5"] = part5.rotate(0,0,-90).translate(-15,0,3);
    scenario["part11"] = part7.translate(0,80,-25);
    scenario["part8"] = part8.rotate(-90,0,0).translate(45,30,-1.5);
    scenario["part9"] = part8.rotate(-90,0,0).translate(45,-34.5,-1.5);
    scenario["part10"] = part10.rotate(90,90,0).translate(-40,3.25,-13);


    scenario.gen_scad();

    return 0;
}
