#ifndef TRANSLATION_H_INCLUDED
#define TRANSLATION_H_INCLUDED

#include <iostream>
#include "AbstractObject.h"
#include "Operator.h"

using namespace std;

class Translation : public Operator
{
public:
    Translation(const AbstractObject& obj, double tx, double ty, double tz);
    Translation(AbstractObject& obj, double tx, double ty, double tz);
    Translation(): tx(0), ty(0), tz(0), obj(0) {}
    Translation(const Translation& t);
    ~Translation();

    Translation& operator=(const Translation& e);

    void gen_scad(int) const;
    Translation& clone() const;
    Translation& duplicate() const;
    void freemem() const;
    void print_ast(int ident) const;

private:
    double tx;
    double ty;
    double tz;

    AbstractObject* obj;
};


#endif // TRANSLATION_H_INCLUDED
