#ifndef TRANSLATION_H_INCLUDED
#define TRANSLATION_H_INCLUDED

#include <sstream>

#include "AbstractObject.h"
#include "UniObject.h"

using namespace std;

/*************************************************************************/
/* Translation class                                                     */
/*-----------------------------------------------------------------------*/
/* These represent UniObjects that contain the object to be translated   */
/* It is an internal class and should NOT be used directly by the users  */
/*************************************************************************/


class Translation : public UniObject
{
public:
    Translation(double tx, double ty, double tz): tx(tx), ty(ty), tz(tz)
    {   id=num; ++num;
        stringstream s;
        s << "Translation CONSTRUCTOR! (" << id << ")";
        debug(s.str());
     }

    ~Translation()
    {   stringstream s;
        s <<"//Translation DESTRUCTOR! (" << id << ")";
        debug(s.str());}

    void gen_scad(int indent) const;
    void print_ast(int indent) const;
    Translation& clone() const;

    static int num;

/* A translation is defined by the translation vector, with three  */
/* components: translation along the x, y and z axes               */
private:
    double tx;
    double ty;
    double tz;

    int id;
};


#endif // TRANSLATION_H_INCLUDED
