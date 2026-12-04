#ifndef OOM_SIMPLEWHEEL_H
#define OOM_SIMPLEWHEEL_H

#include "oom.h"
#include "PrimitivePart.h"


class SimpleWheel : public PrimitivePart
{
    public:
        SimpleWheel(double radius, double axe_radius, double width):radius(radius),axe_radius(axe_radius),width(width){}
        virtual ~SimpleWheel();

        virtual void gen_scad(int indent=0) const;
        virtual void print_ast(int indent) const;
        SimpleWheel& clone() const;
    protected:
        double axe_radius;
        double radius;
        double width;
    private:
        virtual Obj gen_expression() const;

};

#endif // OOM_SIMPLEWHEEL_H
