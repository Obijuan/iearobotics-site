#ifndef OOM_SCENARIO_H
#define OOM_SCENARIO_H

#include "Obj.h"
#include <map>
#include "string.h"

class Scenario
{
    public:
        /** Default constructor */
        Scenario();
        /** Default destructor */
        virtual ~Scenario();
        /**
         * Adds an object to the scenario
         * @param name Name of the object. It must be unique, otherwise it overwrites the object.
         * @param object. The object. It makes a copy of it. The object still belons to the programmer.
         */
        void add_object(string name, const Obj& object);
        /**
         * Generates the OpenScad code of the created scenario
         */
        void gen_scad();
    protected:
    private:
         map<string,Obj> scenario;
};

#endif // OOM_SCENARIO_H
