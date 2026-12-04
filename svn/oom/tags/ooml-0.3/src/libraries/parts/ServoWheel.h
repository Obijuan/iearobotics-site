#ifndef SERVOWHEEL_H
#define SERVOWHEEL_H

#include "SimpleWheel.h"
#include "oom.h"

class ServoWheel: public SimpleWheel
{
    public:
        ServoWheel(double radius, double axe_radius, double width, double servo_radius, double servo_width):
            SimpleWheel(radius,axe_radius,width),servo_radius(servo_radius),servo_width(servo_width){}
        virtual ~ServoWheel();
        virtual void gen_scad(int indent=0) const;
        virtual void print_ast(int indent) const;
        ServoWheel& clone() const;
    protected:
    private:

        virtual Obj gen_expression() const;
        double servo_radius;
        double servo_width;
};

#endif // SERVOWHEEL_H
