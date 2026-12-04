#ifndef EXPR_H_INCLUDED
#define EXPR_H_INCLUDED

#include <iostream>
#include "AbstractObject.h"

using namespace std;

class Expr : public AbstractObject
{
public:
    Expr(): obj(0) {}  //-- Default constructor
    Expr(AbstractObject& obj);
    Expr(const AbstractObject& obj);
    Expr(Expr& e);
    ~Expr();

    void gen_scad(int) const;
    AbstractObject& clone() const;
    AbstractObject& duplicate() const;
    void freemem() const;
    AbstractObject* link();

    Expr& operator=(const AbstractObject& obj);
    Expr& operator=(AbstractObject& obj);
    Expr& operator=(Expr& e);

    Expr& operator+=(const AbstractObject& obj);

    void print_ast(int ident) const;

private:
    //-- Pointer to the abstract object
    AbstractObject* obj;

};



#endif // EXPR_H_INCLUDED
