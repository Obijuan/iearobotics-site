#include "../libraries/core/oom.h"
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


	 CastorWheel wheel = CastorWheel();
	 wheel.set_wheel_radius(10);
	 wheel.set_vertical_radius(5);
	 wheel.set_wheel_thickness(8);
	 wheel.set_axis_radius(3);

	 cout << wheel.gen_scad();

	// cout << wheel.gen_scad();

	// cout << "acabado" << endl;

	 //wheel["support"].gen_scad();

	/* Support support;
	 support.gen_scad();
*/


	 return 0;

}
