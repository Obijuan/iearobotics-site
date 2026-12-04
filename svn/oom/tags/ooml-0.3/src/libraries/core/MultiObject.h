#ifndef MULTIOBJECT_H_INCLUDED
#define MULTIOBJECT_H_INCLUDED

#include "ContainerObject.h"

class Obj;

class MultiObject : public ContainerObject
{
public:
    MultiObject() {}
    ~MultiObject();

    virtual void add(const AbstractObject& obj);
    virtual void add(AbstractObject& obj);
    virtual void add(Obj& e);

protected:
    void clone(MultiObject* obj) const;

};


#endif // MULTIOBJECT_H_INCLUDED
