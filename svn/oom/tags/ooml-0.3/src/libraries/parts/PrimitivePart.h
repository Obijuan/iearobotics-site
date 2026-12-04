#ifndef OOM_PRIMITIVEPART_H
#define OOM_PRIMITIVEPART_H

#include "PrimitiveObject.h"
#include "oom.h"

class PrimitivePart : public PrimitiveObject
{
    public:
        PrimitivePart();
        virtual ~PrimitivePart();
        virtual Obj gen_expression() const = 0;
    protected:
    private:
};

#endif // OOM_PRIMITIVEPART_H
