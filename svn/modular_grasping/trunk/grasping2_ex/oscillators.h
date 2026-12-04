#include "robot.h"

int oscillators_simulation(MySnake *snake);
void oscillators_straight(dReal alfa,dReal k,dReal phase_ini, int direction);
void oscillators_side_winding(dReal alfah, dReal kh, 
                              dReal phase_ini, int direction);
void oscillators_flapping(int phase_ini, int direction);
void oscillators_turning(dReal alfah, dReal alfav, dReal kv,
                         dReal phase_ini, int direction);
void oscillators_rolling(dReal alfa, dReal phase_ini, int direction);
