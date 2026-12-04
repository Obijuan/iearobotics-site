#ifndef TOROID_H_INCLUDED
#define TOROID_H_INCLUDED

#include <iostream>
#include "AbstractObject.h"
#include "PrimitiveObject.h"

using namespace std;

class Toroid : public PrimitiveObject
{
public:
    Toroid() : in_r(0), sec_r(0), quality(0) {}
    /**
     * Constructor
     * @param in_r The radius of the toroid.
     * @param sec_r The radius of the section of the toroid
     * @param quality The number of segments of the section.
     */
    Toroid(double in_r, double sec_r, double quality) : in_r(in_r), sec_r(sec_r), quality(quality)
      {debug("Toroid construct!");}

	/**
     * Sets the Params of the Toroid
     * @param in_r The radius of the toroid.
     * @param sec_r The radius of the section of the toroid
     * @param quality The number of segments of the section.
     */
    inline void params(double in_r, double sec_r, double quality){
		 this->in_r = in_r; this->sec_r=sec_r; this->quality=quality;
	 }
    void gen_scad(int indent=0) const;
    void print_ast(int indent) const;
    Toroid& clone() const;

private:
    double in_r;
    double sec_r;
    double quality;
};


#endif // TOROID_H_INCLUDED
