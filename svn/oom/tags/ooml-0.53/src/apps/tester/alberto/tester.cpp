#include "../libraries/core.h"
#include "../libraries/packages/CastorWheel.h"
#include "../libraries/parts/SimpleWheel.h"
#include "../libraries/parts/ServoWheel.h"
#include "../libraries/parts/Batteryholder.h"


int main(void){

	 /*BatteryHolder batteryH;
	 batteryH.set_num_battery(4);
	 batteryH.set_type_battery(2);
	 batteryH.set_thickness_wall(6);

	 cout << "//This part is " << batteryH.get_width() << "x" << batteryH.get_length() << "x" << batteryH.get_height() << "\n\n\n";

	 batteryH.translate(0,0,0).color(1,0,0).gen_scad();
*/


	 RoundedCube roundCube(30,50,20,5);
	 cout << roundCube.gen_scad();
	// cout << wheel.gen_scad();

	// cout << "acabado" << endl;

	 //wheel["support"].gen_scad();

	/* Support support;
	 support.gen_scad();
*/


	 return 0;

}
