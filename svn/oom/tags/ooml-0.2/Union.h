#ifndef UNION_H_INCLUDED
#define UNION_H_INCLUDED

#include "Operator.h"

class Union : public Operator
{
public:
    Union(const AbstractObject& left, const AbstractObject& right);
    Union(AbstractObject& left, AbstractObject& right);
    Union(const AbstractObject& left, AbstractObject& right);
    Union(AbstractObject& left, const AbstractObject& right);
    Union() : left(0), right(0) {}

    ~Union();

    void gen_scad(int) const;
    Union& clone() const;
    Union& duplicate() const;
    void freemem() const;
    void print_ast(int ident) const;


private:
    AbstractObject* left;
    AbstractObject* right;

};

Union& operator+(AbstractObject& left, AbstractObject& right);
Union& operator+(const AbstractObject& left, AbstractObject& right);
Union& operator+(AbstractObject& left, const AbstractObject& right);
Union& operator+(const AbstractObject& left, const AbstractObject& right);

#endif // UNION_H_INCLUDED
