#ifndef ROTATION_H_INCLUDED
#define ROTATION_H_INCLUDED

#include <sstream>

#include "AbstractObject.h"
#include "UniObject.h"

using namespace std;

/*************************************************************************/
/* Rotation class                                                     */
/*-----------------------------------------------------------------------*/
/* These represent UniObjects that contain the object to be translated   */
/* It is an internal class and should NOT be used directly by the users  */
/*************************************************************************/


class Rotation : public UniObject
{
public:
    Rotation(double ax, double ay, double az): ax(ax), ay(ay), az(az)
    {   id=num; ++num;
        stringstream s;
        s << "Rotation CONSTRUCTOR! (" << id << ")";
        debug(s.str());
     }

    ~Rotation()
    {   stringstream s;
        s <<"//Rotation DESTRUCTOR! (" << id << ")";
        debug(s.str());}

    void gen_scad(int indent) const;
    void print_ast(int indent) const;
    Rotation& clone() const;

    static int num;

/* A translation is defined by the translation vector, with three  */
/* components: translation along the x, y and z axes               */
private:
    double ax; //!< Rotation angle around x axis in grads
    double ay; //!< Rotation angle around y axis in grads
    double az; //!< Rotation angle around z axis in grads

    int id;
};


#endif // ROTATION_H_INCLUDED
