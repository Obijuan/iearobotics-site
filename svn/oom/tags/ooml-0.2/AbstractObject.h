#ifndef ABSTRACTOBJECT_H_INCLUDED
#define ABSTRACTOBJECT_H_INCLUDED

#include <iostream>

using namespace std;

class Translation;

class AbstractObject
{
public:
    AbstractObject(): dynamic_flag(false), _refs(0), copy_by_ref(false) {}

    virtual void gen_scad(int) const =0;
    virtual AbstractObject& clone() const =0;
    virtual AbstractObject& duplicate() const=0;
    virtual void freemem() const = 0;
    Translation& translate(double tx, double ty, double tz);
    virtual AbstractObject* link() =0;
    virtual void print_ast(int indent=0) const=0;

    bool is_dynamic() const;
    void set_dynamic(bool flag);

    int refs() const;
    void inc_refs();
    void dec_refs();

    bool copied_by_ref() const {return copy_by_ref;}
    void set_copy_by_ref(bool ref) {copy_by_ref=ref;}

    void debug() const;

private:
    bool dynamic_flag;  //-- Has been dinamically created?
    int _refs;           //-- How many pointer to this object there are?
    bool copy_by_ref;   //-- Copying behaviour: The object is copied or referenced


};


#endif // ABSTRACTOBJECT_H_INCLUDED
