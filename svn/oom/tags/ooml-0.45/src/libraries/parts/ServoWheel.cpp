#include "ServoWheel.h"

ServoWheel::~ServoWheel()
{
    //dtor
}

string ServoWheel::gen_scad(int indent) const{
    Obj obj = gen_expression();
	 return obj.gen_scad(indent);
}

void ServoWheel::print_ast(int indent) const{
    cout << "//- ";
    spaces(indent);

    //-- Print the cube's properties
    cout << "SERVOWHEEL("<< radius << "," << width << "," << axe_radius <<",";
    cout << servo_radius << "," << servo_width <<")";

    //-- Print the object's properties
    print_properties();
}

ServoWheel& ServoWheel::clone() const{
    ServoWheel* wheel = new ServoWheel(radius, axe_radius, width, servo_radius, servo_width);
    wheel->set_dynamic(true);
    return *wheel;
}

Obj ServoWheel::gen_expression() const{
    Obj wheel = SimpleWheel(radius, axe_radius, width);
    Obj servo = Cylinder(servo_radius,servo_width+0.2); // 0.2 is to avoid exacact coincidence

    wheel = wheel - servo.translate(0,0, width/2 - servo_width/2+0.1); // 0.1 is to avoid exacact coincidence
    return wheel;
}
