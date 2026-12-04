#ifndef UNIOBJECT_H_INCLUDED
#define UNIOBJECT_H_INCLUDED

#include "ContainerObject.h"

class Obj;

/***********************************************************************/
/* UniObject Class                                                     */
/*---------------------------------------------------------------------*/
/* UniObjects are ContainerObjects that only contain one Object        */
/* They represent unary operations performed to the contained object,  */
/* such as translations, rotations, scaling, mirroring and so on       */
/***********************************************************************/

class UniObject: public ContainerObject
{
public:
    UniObject();
    ~UniObject();

    //-- Adding object to the container
    virtual void add(const AbstractObject& obj);
    virtual void add(AbstractObject& obj);

    //-- Object of type Obj are added in a different way,
    //-- for optimization purposes
    virtual void add(Obj& e);

    virtual void add(Union& c);

protected:

    //-- Generic method for cloning an UniObject
    void clone(UniObject* obj) const;

    //-- Remove the object from the container. The object
    //-- is removed is possible
    void unlink();

};

#endif // UNIOBJECT_H_INCLUDED
