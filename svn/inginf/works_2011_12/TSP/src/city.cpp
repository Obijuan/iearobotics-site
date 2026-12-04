#include "city.h"

City::City(double _x, double _y){
    set_x(_x);
    set_y(_y);
}

void City::set_x(double _x){
    x=_x;
}

void City::set_y(double _y){
    y=_y;
}

double City::get_x(){
    return x;
}

double City::get_y(){
    return y;
}
