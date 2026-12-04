#define MODULE_NAME "TargetModule"

#include "targetmodule.h"
#include "targetmodule_names.h"

#include <rdkcore/robot/robotmodule.h>
#include <rdkcore/logging/logging.h>
#include <rdkcore/ns.h>
#define LOGGING_MODULE MODULE_NAME

namespace RDK2 { namespace RAgent {

bool TargetModule::initConfigurationProperties()
{
	SESSION_TRY_START(session)
		// put false in the second parameter if you want the module disabled for default
		// add a third parameter valued false if you don't want the state property
		Common::createDefaultProperties(session, true);
		session->createStorage("RLaserData", PROPERTY_LASER_DATA, "Laser data (please link)");
  		session->createDouble(PROPERTY_DESIRED_SPEED, "Desired speed of the robot (please link to the robot)", RDouble::M_SEC, 0.01);
  		session->createDouble(PROPERTY_DESIRED_JOG, "Desired jog of the robot (please link to the robot)", RDouble::RAD_SEC, 0.0);
		session->createDouble(PROPERTY_PROPORTIONAL_ACTION, "Proportional movement in direction regulator", RDouble::M, 0.1);
  		session->createDouble(PROPERTY_CONTROL_SPEED, "Initial speed of the robot", RDouble::M, 0.3);
  		session->createDouble(PROPERTY_REDUCE_SPEED, "Parameter to reduce speed", RDouble::M, 0.0);
  		session->createDouble(PROPERTY_ANGLE, "Where do you read laser data", RDouble::M, 35);
		session->createPose(PROPERTY_TARGET_DATA, "Posession of the target (please link)", Point2od(0,0,0));
		session->createPose(PROPERTY_POSE, "Possesion of the robot (please link)",Point2od(0,0,0));


	SESSION_END(session)
	return true;
	SESSION_CATCH_TERMINATE(session)
	return false;
}

// bool TargetModule::initInterfaceProperties() { }

bool TargetModule::init()
{
	// in the init() function you should initialize everything your module needs (drivers initialization,
	// sockets, and so on); all modules wait for all init() before they start
	SESSION_TRY_START(session)
                        session->listenToTimer(100);
	SESSION_END(session)
	return true;
	SESSION_CATCH_TERMINATE(session)
	return false;
}

void TargetModule::exec()
{
	while (session->wait(), !exiting) {
		SESSION_TRY_START(session)
                double speed = session->getDouble(PROPERTY_CONTROL_SPEED);
		Point2od ropose= session->getPose(PROPERTY_POSE);
		Point2od tarpose= session->getPose(PROPERTY_TARGET_DATA);

                //RDK_DEBUG_PRINTF("rpose:%f tpose:%f", ropose.x, tarpose.x);
		
                double angle= ropose.thetaWith(tarpose);
                double correction= ropose.theta-angle;
                double Jog;



                Jog=0;

                if (correction < 0) correction += deg2rad(360);
                if (correction > deg2rad(360)) correction -= deg2rad(360);

                 //RDK_DEBUG_PRINTF("Theta with %f, correction %f", rad2deg(angle), rad2deg(correction));

                if(correction>deg2rad(10) && correction < deg2rad(180)){
                        speed=0;
                        Jog=deg2rad(15);
                        //double jog_control = correction/deg2rad(10);
                        //if (jog_control > deg2rad(15)) jog_control=deg2rad(15);
                        //Jog=-deg2rad(jog_control);

                }else if(correction<deg2rad(350) && correction>=deg2rad(180)) {
                    //double jog_control = correction/deg2rad(10);
                    //if (jog_control > deg2rad(15)) jog_control=deg2rad(15);
                    //Jog=deg2rad(jog_control);
                    Jog=deg2rad(15);
                    speed=0;
                }

		double dist= ropose.distTo(tarpose);
		
		if(dist<0.5){
                        speed=0;
                        Jog=0;
		}

		session->setDouble(PROPERTY_DESIRED_SPEED, speed);
		session->setDouble(PROPERTY_DESIRED_JOG, Jog);
		SESSION_END_CATCH_TERMINATE(session)
	}
}

// implement this if you need to force the exec to go out of the loop
// if the thread may be waiting not for the session->wait() semaphore:
// on closing, the main thread will set the exiting variables, call this exitRequested()
// function and then signal the session semaphores
// void TargetModule::exitRequested() { }

// implement this if you need to clean up things after the exec has exited
// void TargetModule::cleanup() { }

// void TargetModule::asyncAgentCmd(cstr cmd)
// {
//	SESSION_TRY_START(asyncSession)
//	// here you can parse 'cmd'
//	SESSION_END_CATCH_TERMINATE(asyncSession)
// }

MODULE_FACTORY(TargetModule);

}} // namespace
