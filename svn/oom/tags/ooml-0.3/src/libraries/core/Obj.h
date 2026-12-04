#ifndef EXPR_H_INCLUDED
#define EXPR_H_INCLUDED

#include "AbstractObject.h"
#include "UniObject.h"

/***************************************************************************/
/* Obj class                                                              */
/*-------------------------------------------------------------------------*/
/* Objesions are UniObject that represent the operations with Objects     */
/* Objesion are the root node of the sintax abstract trees for performing */
/* the operations                                                          */
/*                                                                         */
/* This is the main class used by the user for constructing objects from   */
/*  primitive Objects by means of operations                               */
/***************************************************************************/

class Obj : public UniObject
{
public:

    //-- Default Constructor
    Obj() {}

    //-- General constructors
    Obj(AbstractObject& obj)
        {debug("Obj constructor AbstractObject"); add(obj);}

    Obj(const AbstractObject& obj)
        {debug("Obj constructor AbstractObject const"); add(obj);}

    //-- Optimizing constructors. An expresion that contains another
    //-- expresion is simplified so that there is only one Obj node
    //-- as the root
    Obj(Obj& e);
    Obj(const Obj& e);

    //-- Destructor!
    ~Obj();

    /** Particular translate operation only for Objesions for
     * optimization purposes. When an expresion is translated,
     * only the children are affected. The Obj node is removed, as it
     * should be only in the root
     */
    AbstractObject& translate(double tx, double ty, double tz);

    /** Particular rotate operation only for Objesions for
     * optimization purposes. When an expresion is rotated,
     * only the children are affected. The Obj node is removed, as it
     * should be only in the root
     */
    AbstractObject& rotate(double ax, double ay, double az);


    void add_to(ContainerObject& c);
    void add_to(ContainerObject& c) const;

    //-- Assigment operation. Two expresion can be assign
    Obj& operator=(const AbstractObject& obj);
    Obj& operator=(AbstractObject& obj);
    Obj& operator=(Obj& e);

    Obj& operator+=(const AbstractObject& obj);
    Obj& operator+=(Obj& e);

    virtual void gen_scad(int indent=0) const;
    virtual void print_ast(int indent) const;

    Obj& clone() const;

};



#endif // EXPR_H_INCLUDED
