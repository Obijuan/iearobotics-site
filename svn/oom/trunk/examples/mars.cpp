#include <core/IndentWriter.h>
#include <core/Difference.h>
#include <core/Union.h>
#include <core/Intersection.h>
#include <components/RoundedTablet.h>
#include <components/Cube.h>
#include <components/Cylinder.h>
#include <components/Sphere.h>
#include <components/Toroid.h>
#include <components/RoundedCylinder.h>
#include <parts/FutabaS3003.h>
#include <parts/Bearing.h>

#include <iostream>
#include <fstream>

using namespace std;


int main(){


//PART 1

    //Bearing support.
        Component cylinder1 = Cylinder(42, 18);
        Component cylinder2 = Cylinder(28, 18);
        Component cylinder3 = Cylinder(20, 18);

    //Union between part 1 and parts 2 and 3.
        Component grooveA = Cube(15,10,8);
        Component grooveB = Cube(20,20,12);
        Component groove = grooveB.translatedCopy(33,0,0)
                           - grooveA.translatedCopy(35,0,2)
                           - grooveA.translatedCopy(36,0,2)
                           + grooveB.translatedCopy(-33,0,0)
                           - grooveA.translatedCopy(-35,0,2)
                           - grooveA.translatedCopy(-36,0,2)
                           - cylinder2
                           - grooveA.rotatedCopy(0,90,90).translatedCopy(35,10,0)
                           - grooveA.rotatedCopy(0,90,90).translatedCopy(-35,10,0);

    //Shape to attach gripper to part 1.
        Component support_gripper = Cylinder(22.96, 16)
                                    - Cylinder(17.64, 16)
                                    - Cube(8,50,20).translatedCopy(0,0,7)
                                    - Cube(50,50,20).translatedCopy(36,0,10)
                                    - Cube(50,50,20).translatedCopy(-36,0,10)
                                    - Cube(50,50,20).translatedCopy(39.46,0,0);

    //Holes for part 14.
        Component gap = RoundedTablet(4,7,50,0.7).translate(12.9,0,0);
        Component fourGap = gap
                            + gap.rotatedCopy(0,0,90)
                            + gap.rotatedCopy(0,0,180)
                            + gap.rotatedCopy(0,0,270);

    //Union between part 1 and part 11. It's the main axis.
        Component joint_base = RoundedTablet(22,22,16,2)
                               - RoundedTablet(15,15,16,1);

    //External bearing.
        Component part1_a = Bearing(37.8, 12, 0)
                            - (cylinder1 - cylinder2)
                            - cylinder3
                            + support_gripper.translatedCopy(0,0,14)
                            + groove;

    //Internal bearing.
        Component part1_b = Bearing(27, 12, 0)
                            - (cylinder1 - cylinder3)
                            - fourGap
                            + joint_base.translatedCopy(0,0,14);

    //Union between both bearing.
        Component part1 = part1_a + part1_b;


//PART 2

    //Gateways: T-shaped unions between servos and bearing. Two kinds.
        Component supportA = Cube(40,20,2.5);
        Component supportB = Cube(40,25,2.5);
        Component supportC = Cube(40,2.5,12);

        Component support1 = supportA
                             + supportC
                             + supportC.translatedCopy(0,-9,0)
                             + supportC.translatedCopy(0,9,0);

        Component support2 = supportB
                             + supportC.rotatedCopy(0,0,180)
                             + supportC.rotatedCopy(0,0,180).translatedCopy(0,-11.5,0)
                             + supportC.rotatedCopy(0,0,180).translatedCopy(0,11.5,0);

    //All these holes are needed for servo attachment.
        Component hole_servo = RoundedTablet(20.5,41.5,14,1);//Main hole.
        Component hole_wire_servo = Cube(6,5,14);//Hole for wires.
        Component hole_bolt_servo = Cube(20,8,12);//Difference to get a surface for bolts of servos.
        Component bolt = Cylinder(1.8,35);//Bolt holes.
        Component surface = Cube(40,25,0.4);//Surface necessary to print.


        Component part2 = ( support1 + supportC.translatedCopy(0,1,0)
                            + supportC.translatedCopy(0,-1,0) ).translatedCopy(42,0,0)
                            + support2.rotatedCopy(0,0,270).translatedCopy(50,23,0)
                            + support2.rotatedCopy(0,0,90).translatedCopy(50,53,0)
                            - hole_bolt_servo.translatedCopy(50,15.25,7.5)
                            - hole_bolt_servo.translatedCopy(50,64.75,7.5)
                            - bolt.translatedCopy(55,14,0)
                            - bolt.translatedCopy(45,14,0)
                            - bolt.translatedCopy(55,65,0)
                            - bolt.translatedCopy(45,65,0)
                            - hole_wire_servo.translatedCopy(50,19,0)
                            + surface.rotatedCopy(0,0,270).translatedCopy(50,23,-1.1)
                            + surface.rotatedCopy(0,0,270).translatedCopy(50,53,-1.1)
                            - hole_servo.translatedCopy(50,40,0)
                            - hole_servo.translatedCopy(27,0,0)
                            + supportC.rotatedCopy(0,0,90).translatedCopy(38.5,10,0)
                            + grooveA.translatedCopy(30,0,-2);


//PART 3

    //Mirrored servo support.
        Component part3 = part2.mirroredCopy(1,0,0);


//PART 4

    //Union between part 4 and external bearing (part 1). It includes a spring support.
        Component gripper = Cylinder(28, 10)
                            - Cylinder(23.24, 11)
                            - Cube(80,80,20).translate(40,0,0)
                            + Cube(7.9,10,10).translate(3.95,23,0)
                            + Cube(7.9,10,10).translate(3.95,-23,0)
                            + Cube(9.9,8,10).translate(2.95,-30,0)
                            - Cylinder(3.1, 6).rotate(90,0,0).translate(2.95,-31.1,0);

    //Vertical walls for gateway.
        Component v_wall = Cylinder(55,12)
                           - Cylinder(52.5,13)
                           + Cylinder(46.25,12)
                           - Cylinder(43.75,13)
                           + Cylinder(37.5,12)
                           - Cylinder(35,13);

    //Gateway between gripper and the servo support (part 7).
        Component part4 = ( Cylinder(55,2.5)
                            - Cylinder(35,8)
                            + v_wall
                            - Cube(120).translate(60,0,0)
                            - Cube(120).translate(60,0,0).rotate(0,0,45) ).translatedCopy(-19,45,16)

                          + gripper.translatedCopy(9,0,17)
                          + Cube(8,39,14).translatedCopy(-15,0,15)

                          + (grooveA
                             + Cube(2.5,20,12).translate(-6.9,0,-2) ).rotatedCopy(0,0,45).translatedCopy(-46.75,80.75,18);


//PART 5

    //Mirrored gripper.
        Component part5 = part4.mirroredCopy(0,0,1);


//PART 6

    //Union between the gripper (part 4) and the servo support (part 7).
        Component part6 = support1
                          + (grooveA
                             + Cube(2.5,20,12).translate(-6.9,0,-2) ).translate(25.7,0,2)

                          + grooveB.translatedCopy(-10,0,0)
                          - grooveA.translatedCopy(-13,0,2);


//PART 7

    //Servo support.
        Component part7 = grooveB.rotatedCopy(0,0,-45).translatedCopy(-104.85,-12.15,18)
                          + support1.rotatedCopy(0,0,-45).translatedCopy(-132,15,18)
                          + support1.rotatedCopy(0,0,-45).translatedCopy(-112,-5,18)
                          + (support2.rotatedCopy(0,0,270).translatedCopy(50,23,0)
                             + support2.rotatedCopy(0,0,90).translatedCopy(50,53,0) ).translatedCopy(-190,16,18)

                          //Servo elements.
                          - hole_wire_servo.translatedCopy(50,19,0).scaledCopy(1,1,5).translatedCopy(-190,16,18)
                          - hole_bolt_servo.translatedCopy(50,15.25,6).translatedCopy(-190,16,18)
                          - hole_bolt_servo.translatedCopy(50,64.75,6).translatedCopy(-190,16,18)
                          - hole_bolt_servo.translatedCopy(50,20,6).translatedCopy(-190,16,18)
                          - bolt.translatedCopy(55,65,0).translatedCopy(-190,16,18)
                          - bolt.translatedCopy(45,65,0).translatedCopy(-190,16,18)
                          - bolt.translatedCopy(55,14,0).translatedCopy(-190,16,18)
                          - bolt.translatedCopy(45,14,0).translatedCopy(-190,16,18)

                          //It is necessary to print on the air.
                          + surface.rotatedCopy(0,0,270).translatedCopy(-140,69,17)
                          + surface.rotatedCopy(0,0,270).translatedCopy(-140,40,17)

                          //Decorator gaps.
                          - supportC.rotatedCopy(0,0,-45).translatedCopy(-148,14.7,18)
                          - supportC.rotatedCopy(0,0,90).translatedCopy(-154,15,18)
                          - supportC.rotatedCopy(0,0,90).translatedCopy(-131,40,25.25)
                          - supportC.rotatedCopy(0,0,90).translatedCopy(-133,40,25.25)

                          - supportC.rotatedCopy(0,0,90).translatedCopy(-142.5,40,25.25)
                          - supportC.rotatedCopy(0,0,90).translatedCopy(-145,40,25.25)

                          - supportC.rotatedCopy(0,0,90).translatedCopy(-131,43,10.75)
                          - supportC.rotatedCopy(0,0,90).translatedCopy(-133.5,43,10.75)
                          - supportC.rotatedCopy(0,0,90).translatedCopy(-136,45,10.75)
                          - supportC.rotatedCopy(0,0,90).translatedCopy(-137.5,50,10.75)

                          - supportC.rotatedCopy(0,0,90).translatedCopy(-142.5,40,10.75)
                          - supportC.rotatedCopy(0,0,90).translatedCopy(-145,40,10.75)
                          - supportC.rotatedCopy(0,0,90).translatedCopy(-146,40,10.75)

                          - supportC.rotatedCopy(0,0,-45).translatedCopy(-135.2,14.7,10.75)
                          - supportC.scaledCopy(0.4,1,1).rotatedCopy(0,0,-45).translatedCopy(-128.9,21,10.75)
                          - supportC.scaledCopy(0.4,1,1).rotatedCopy(0,0,-45).translatedCopy(-129.9,20,10.75)

                          - supportC.rotatedCopy(0,0,-45).translatedCopy(-135.2,14.7,25.25)
                          - supportC.scaledCopy(0.4,1,1).rotatedCopy(0,0,-45).translatedCopy(-128.9,21,25.25)
                          - supportC.scaledCopy(0.4,1,1).rotatedCopy(0,0,-45).translatedCopy(-129.9,20,25.25)

                          //Servo gap.
                          - hole_servo.translatedCopy(-140,56,18)

                          //Joint gap.
                          - grooveA.rotatedCopy(0,0,-45).translatedCopy(-102,-15,20);


//PART 8

    //Mirrored servo support.
        Component part8 = part7.mirroredCopy(0,0,1);


//PART 9

    //Support wheel.
        Component wheel = RoundedCylinder(30,30,3.5);

    //Holes wheel.
        Component wheel_gap = Cylinder(20,30);
        Component wheel_gap2 = Cylinder(10.5,30);
        Component wheel_gap3 = Cylinder(4.25,30);
        Component wheel_toroid_gap = Toroid(30.3,1.8,80);

    //Arrows.
        Component triangle1 = Cube(5,5,1);
        Component triangle2 = Cube(5,5,6);
        Component arrow = triangle1 - triangle2.translatedCopy(-2.5,-2.5,0);

    //Wheel with holes.
        Component _wheel = wheel
                          - wheel_gap.translatedCopy(0,0,6)
                          - wheel_gap3.translatedCopy(0,0,-15)
                          - wheel_gap2.translatedCopy(0,0,4);
        _wheel.rotate(-90,0,0);

    //Loop for arrows.
        for(int i=0; i<20; i++)
            _wheel = _wheel
                     + arrow.rotatedCopy(0,0,-45).translatedCopy(0,5,30.5).rotatedCopy(0,20*i,0)
                     + arrow.rotatedCopy(0,0,-45).translatedCopy(0,-5,30.5).rotatedCopy(0,20*i,0);

    //Subtract a toroid to include an elastic band.
        Component part9 = _wheel
                          - wheel_toroid_gap.rotatedCopy(90,0,0);


//PART 10

    //Mirrored wheel.
        Component part10 = part9.mirroredCopy(0,0,1);


//PART 11

    //Holes to attach to part 12.
        Component gap2 = Cube(5.2,5.2,13).translate(0,10,0);
        Component fourGap2 = gap2
                             + gap2.rotatedCopy(0,0,90)
                             + gap2.rotatedCopy(0,0,180)
                             + gap2.rotatedCopy(0,0,270);

    //Also a cubed shape is included to link it part 1.
        Component part11 = Cylinder(16.5,10,100,false)
                           - RoundedTablet(22.1,22.1,16,2).translate(0,0,14)
                           + RoundedTablet(14.9,14.9,16,1).translate(0,0,10)
                           - Cube(8,8,16).translate(0,0,10)
                           - fourGap2;


//PART 12

    //Cubes to attach to part 11.
        Component closing1 = Cube(4.8,4.8,5).translate(0,10,5);
        Component fourClosing1 = closing1
                             + closing1.rotatedCopy(0,0,90)
                             + closing1.rotatedCopy(0,0,180)
                             + closing1.rotatedCopy(0,0,270);

    //This part only joins part 11 and the robot base (part 13). It's necessary because of the inability to print some segments on the air.
        Component part12 = RoundedTablet(35,30,5,4,false,true,true,false).translate(2.5,0,0)
                           + Cube(7.125,4.75,7).translatedCopy(21.06,7.5,1)
                           + Cube(7.125,4.75,7).translatedCopy(21.06,-7.5,1)
                           + fourClosing1;


//PART 13

    //Battery support.
        Component battery = Cube(49.5,30,8).translate(0,0,28)
                            - Cube(25,30,6).translate(0,0,30)
                            + Cube(7,30,20).translate(21.25,0,14)
                            + Cube(7,30,20).translate(-21.25,0,14)
                            - Cube(7,15,12).translate(-18.25,0,16)
                            - Cube(7,15,12).translate(18.25,0,16);

    //Robot base. It includes bolt holes for skymega.
        Component part13 = RoundedTablet(75,90,8,12)
                          - RoundedTablet(25,25,14,5)
                          - RoundedTablet(20,20,14,5).translate(15,30,0)
                          - RoundedTablet(20,20,14,5).translate(-15,30,0)
                          - RoundedTablet(20,20,14,5).translate(15,-30,0)
                          - RoundedTablet(20,20,14,5).translate(-15,-30,0)
                          - Cube(7.5,5,15).translatedCopy(28.5,7.5,0)
                          - Cube(7.5,5,15).translatedCopy(28.5,-7.5,0)
                          - Cube(7.5,5,15).translatedCopy(-28.5,7.5,0)
                          - Cube(7.5,5,15).translatedCopy(-28.5,-7.5,0)
                          - bolt.translatedCopy(15,15,0)
                          - bolt.translatedCopy(15,-15,0)
                          - bolt.translatedCopy(-15,15,0)
                          - bolt.translatedCopy(-15,-15,0)
                          + battery;


//PART 14

    //Segment 1 which attaches to part 1.
        Component joint = Cube(9,4,15)
                          + Cube(14,8,2).translate(0,0,8.5)
                          + Cube(14,10,20).translate(0,0,19.5);

    //Segment 2 which attaches to part 1.
        Component joint2 = Cube(16,4,15)
                           + Cube(18,8,2).translate(0,0,8.5)
                           + Cube(18,10,20).translate(0,0,19.5);

    //Servo support to control the position of the base.
        Component part14 = joint.translatedCopy(-35,8.1,-9.5)
                           + joint.translatedCopy(35,8.1,-9.5)
                           + joint2.translatedCopy(33,-12.1,-9.5)
                           + joint2.translatedCopy(-33,-12.1,-9.5)
                           + Cube(28,10,4).translate(28,-12.1,19.05)
                           + Cube(28,10,4).translate(-28,-12.1,19.05)
                           + Cube(26,10,4).translate(29,8.1,19.05)
                           + Cube(26,10,4).translate(-29,8.1,19.05)
                           + RoundedTablet(32,60,4,4).translate(0,10.5,19.05)
                           - FutabaS3003(true).scale(1.01,1.01,1).rotate(180,0,0).translate(-10.5,31.3,43.6);


//PART 15

    //Holes for part 8.
        Component closing2 = RoundedTablet(3.7,6.8,12.5,0.7).translate(12.9,0,-6.25);
        Component fourClosing2 = closing2
                            + closing2.rotatedCopy(0,0,90)
                            + closing2.rotatedCopy(0,0,180)
                            + closing2.rotatedCopy(0,0,270);

    //Rotation axe of the servo that turns the internal bearing.
        Component part15 = fourClosing2
                           + Cylinder(15,7,100,false)
                           - Cylinder(10.5,2,100,false).translate(0,0,1)
                           - Cylinder(4.5,20,100,false).translate(0,0,-2)
                           - Cylinder(11,20,100,false).translate(0,0,-19);


//PART 16
     
    //Part to hold the spring.
        Component part16 = RoundedTablet(9.9,10,9,2).rotate(90,0,0)
                           + RoundedTablet(15,15,3,3).rotate(90,0,0).translate(0,-3,0)
                           - Cylinder(3.1, 8).rotate(90,0,0).translate(0,2,0);
        




//OUT


        IndentWriter writer1, writer2, writer3, writer4, writer5, writer6, writer7, writer8,
        writer9, writer10, writer11, writer12, writer13, writer14, writer15, writer16;

        writer1 << part1;
        writer2 << part2;
        writer3 << part3;
        writer4 << part4;
        writer5 << part5;
        writer6 << part6;
        writer7 << part7;
        writer8 << part8;
        writer9 << part9;
        writer10 << part10;
        writer11 << part11;
        writer12 << part12;
        writer13 << part13;
        writer14 << part14;
        writer15 << part15;
        writer16 << part16;


    //Output files which contains the OpenSCAD code.
        ofstream os1("part1 - Bearing (x2).scad");
        ofstream os2("part2 - Servo support (x2).scad");
        ofstream os3("part3 - Servo support (x2).scad");
        ofstream os4("part4 - Gripper (x1).scad");
        ofstream os5("part5 - Gripper (x1).scad");
        ofstream os6("part6 - Auxiliar support (x2).scad");
        ofstream os7("part7 - Servo support (x1).scad");
        ofstream os8("part8 - Servo support (x1).scad");
        ofstream os9("part9 - Wheel (x3).scad");
        ofstream os10("part10 - Wheel (x3).scad");
        ofstream os11("part11 - Bearing joint (x2).scad");
        ofstream os12("part12 - Auxiliar joint (x2).scad");
        ofstream os13("part13 - Base robot (x1).scad");
        ofstream os14("part14 - Servo support (x2).scad");
        ofstream os15("part15 - Servo crown (x2).scad");
        ofstream os16("part16 - Spring support (x2).scad");


    //Generate the OpenSCAD code.
        os1 << writer1;
        os2 << writer2;
        os3 << writer3;
        os4 << writer4;
        os5 << writer5;
        os6 << writer6;
        os7 << writer7;
        os8 << writer8;
        os9 << writer9;
        os10 << writer10;
        os11 << writer11;
        os12 << writer12;
        os13 << writer13;
        os14 << writer14;
        os15 << writer15;
        os16 << writer16;


    //Close files.
        os1.close();
        os2.close();
        os3.close();
        os4.close();
        os5.close();
        os6.close();
        os7.close();
        os8.close();
        os9.close();
        os10.close();
        os11.close();
        os12.close();
        os13.close();
        os14.close();
        os15.close();
        os16.close();


return 0;
}
