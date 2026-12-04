#include <iostream>
#include <sstream>
#include "ContainerObject.h"

using namespace std;

ContainerObject::~ContainerObject()
{
    stringstream s;
    s << "Container destructor. Children: " << obj.size();
    debug(s.str());

     if (this->get_refs()==0) {
        //-- go though all the children...
        for (unsigned int i=0; i<obj.size(); ++i) {
            if (this->obj[i] && this->obj[i]->is_dynamic()) {
                this->obj[i]->dec_refs();
                delete this->obj[i];
                this->obj[i]=0;
            }
        }
    }
    else {
        this->dec_refs();
    }
}

void ContainerObject::print_ast(string id, int indent) const
{
    cout << "//- ";
    spaces(indent);

    //-- Print the object type
    cout << id;

    //-- Print the object's properties
    print_properties();

    //-- If there are children... print the ast of all of them!
    if (obj.size()) {
        for (unsigned int i=0; i<obj.size(); ++i) {
            if (obj[i])
                obj[i]->print_ast(indent+2);
            else {
                cout << "//- ";
                spaces(indent+2);
                cout << "NULL" << endl;
            }
        }
    }
    //-- No children... a NULL Container!
    else {
        cout << "//- ";
        spaces(indent+2);
        cout << "NULL" << endl;
    }
}

void ContainerObject::gen_scad(string id, int indent) const
{
    spaces(indent);

    cout << id << endl;

    //-- If there are children... print the ast of all of them!
    if (obj.size()) {
        for (unsigned int i=0; i<obj.size(); ++i) {
            if (obj[i])
              obj[i]->gen_scad(indent+2);
            else {
                cout << "//- ";
                spaces(indent+2);
                cout << "NULL" << endl;
            }
        }
    }
    //-- No children... a NULL UNION!
    else {
        cout << "//- ";
        spaces(indent+2);
        cout << "NULL" << endl;
    }
}


