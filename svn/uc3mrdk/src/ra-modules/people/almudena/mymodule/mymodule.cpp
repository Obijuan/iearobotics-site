#define MODULE_NAME "MyModule"

#include "mymodule.h"
#include "mymodule_names.h"
#include <rdkcore/rsensordata/rlaserdata.h>

#include <rdkcore/robot/robotmodule.h>
#include <rdkcore/logging/logging.h>
#include <rdkcore/ns.h>
#define LOGGING_MODULE MODULE_NAME

using namespace RDK2::RMaps;
using namespace RDK2::Geometry;
using namespace std;

namespace RDK2 { namespace RAgent {

bool MyModule::initConfigurationProperties()
{
	SESSION_TRY_START(session)
		Common::createDefaultProperties(session, true);

		session->createStorage("RLaserData", PROPERTY_LASER_DATA, "Laser data (please link)");
  		session->createDouble(PROPERTY_DESIRED_SPEED, "Desired speed of the robot (please link to the robot)", RDouble::M_SEC, 0.01);
  		session->createDouble(PROPERTY_DESIRED_JOG, "Desired jog of the robot (please link to the robot)", RDouble::RAD_SEC, 0.0);
		session->createDouble(PROPERTY_PROPORTIONAL_ACTION, "Proportional movement in direction regulator", RDouble::M, 0.1);
  		session->createDouble(PROPERTY_CONTROL_SPEED, "Initial speed of the robot", RDouble::M, 0.3);
  		session->createDouble(PROPERTY_REDUCE_SPEED, "Parameter to reduce speed", RDouble::M, 0.0);
  		session->createDouble(PROPERTY_ANGLE, "Where do you read laser data", RDouble::M, 35);

	SESSION_END(session)
	return true;
	SESSION_CATCH_TERMINATE(session)
	return false;
}

// bool MyModule::initInterfaceProperties() { }

bool MyModule::init()
{
	// in the init() function you should initialize everything your module needs (drivers initialization,
	// sockets, and so on); all modules wait for all init() before they start
	SESSION_TRY_START(session)
		// here you can declare the events you are waiting in the main exec() loop,
		// for example:
		session->listenToTimer(500.);
	SESSION_END(session)
	return true;
	SESSION_CATCH_TERMINATE(session)
	return false;
}

void MyModule::exec()
{
	while (session->wait(), !exiting) {
		SESSION_TRY_START(session)
		RLaserData* laserData = session->getObjectCloneAs<RLaserData>(PROPERTY_LASER_DATA);
			double proportional = session->getDouble(PROPERTY_PROPORTIONAL_ACTION);
  			double speed = session->getDouble(PROPERTY_CONTROL_SPEED);
  			double angle = session->getDouble(PROPERTY_ANGLE);
			int size;
			double reading, Jog;
			double left, right;
			int ralert=0, lealert=0;
			size=laserData->points.size();
                        for(int i=(size/5); i<(size/2);i++){
				 reading=laserData->points[i].reading;

                                 if(i==size/5){
                                          left=laserData->points[size/5].reading;
                                          RDK_DEBUG_PRINTF("left = %f", left);
				 }
				 if (reading<0.5){
                                          speed=-0.02;
                                          lealert=1;
					  break;
				 }
			}

                        for(int i=(size/2); i<(4*size/5);i++){
				 reading=laserData->points[i].reading;

                                 if(i==((4*size/5)-1)){
                                          right=laserData->points[4*size/5].reading;
                                          RDK_DEBUG_PRINTF("right = %f", right);
				 }

				 if (reading<0.5){
                                          speed=-0.02;
					  ralert=1;
					  break;
				 }

			}

			if(lealert==1){
				 Jog=deg2rad(15);
			}else if(ralert==1){
				 Jog=deg2rad(-15);
			}else{
				 Jog=0;
			}

			session->setDouble(PROPERTY_DESIRED_SPEED, speed);
			session->setDouble(PROPERTY_DESIRED_JOG, Jog);

			delete laserData;
                SESSION_END_CATCH_TERMINATE(session)
	}
}

// implement this if you need to force the exec to go out of the loop
// if the thread may be waiting not for the session->wait() semaphore:
// on closing, the main thread will set the exiting variables, call this exitRequested()
// function and then signal the session semaphores
// void MyModule::exitRequested() { }

// implement this if you need to clean up things after the exec has exited
// void MyModule::cleanup() { }

// void MyModule::asyncAgentCmd(cstr cmd)
// {
//	SESSION_TRY_START(asyncSession)
//	// here you can parse 'cmd'
//	SESSION_END_CATCH_TERMINATE(asyncSession)
// }

MODULE_FACTORY(MyModule);

}} // namespace
