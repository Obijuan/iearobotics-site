#define MODULE_NAME "ControllerModule"

#include "controllermodule.h"
#include "controllermodule_names.h"
#include <rdkcore/rsensordata/rlaserdata.h>
#include <rdkcore/rsensordata/rsonardata.h>


#include <rdkcore/robot/robotmodule.h>
#include <rdkcore/logging/logging.h>
#include <rdkcore/ns.h>
#define LOGGING_MODULE MODULE_NAME

namespace RDK2 { namespace RAgent {

bool ControllerModule::initConfigurationProperties()
{
	SESSION_TRY_START(session)
		// put false in the second parameter if you want the module disabled for default
		// add a third parameter valued false if you don't want the state property
		Common::createDefaultProperties(session, true);
		session->createStorage("RSonarData", PROPERTY_SONAR_DATA, "Sonar data (please link)");
		session->createStorage("RIRData", PROPERTY_IR_DATA, "IR data (please link)");
		session->createStorage("RirData", PROPERTY_ir_DATA, "ir data (please link)");
  		session->createDouble(PROPERTY_DESIRED_SPEED, "Desired speed of the robot (please link to the robot)", RDouble::M_SEC, 0.01);
  		session->createDouble(PROPERTY_DESIRED_JOG, "Desired jog of the robot (please link to the robot)", RDouble::RAD_SEC, 0.0);
		session->createDouble(PROPERTY_PROPORTIONAL_ACTION, "Proportional movement in direction regulator", RDouble::M, 0.1);
                session->createDouble(PROPERTY_CONTROL_SPEED, "Initial speed of the robot", RDouble::M_SEC, 0.3);
                session->createDouble(PROPERTY_CONTROL_JOG, "Initial jog of the robot", RDouble::RAD_SEC, 0.1);
  		session->createDouble(PROPERTY_REDUCE_SPEED, "Parameter to reduce speed", RDouble::M, 0.0);
  		session->createDouble(PROPERTY_ANGLE, "Where do you read laser data", RDouble::M, 35);
	SESSION_END(session)
	return true;
	SESSION_CATCH_TERMINATE(session)
	return false;
}

// bool ControllerModule::initInterfaceProperties() { }

bool ControllerModule::init()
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

void ControllerModule::exec()
{
	while (session->wait(), !exiting) {
		SESSION_TRY_START(session)

                        //SonarData* sonarData = session->getObjectCloneAs<RSonarData>(PROPERTY_SONAR_DATA);
                        SonarData* IRData = session->getObjectCloneAs<RSonarData>(PROPERTY_IR_DATA);
                        SonarData* irData = session->getObjectCloneAs<RSonarData>(PROPERTY_ir_DATA);
			double proportional = session->getDouble(PROPERTY_PROPORTIONAL_ACTION);
  			double speed = session->getDouble(PROPERTY_CONTROL_SPEED);
                        double Jog = session->getDouble(PROPERTY_CONTROL_JOG);
  			double angle = session->getDouble(PROPERTY_ANGLE);
                        double reading, devices, reading2;
			double left, right;
                        int ralert=0, lealert=0, i ;

                        devices=IRData->devices.size();



                        reading=IRData->devices[0].reading;
                        reading2=irData->devices[1].reading;

                        if(reading<0.11){
                            speed=0;
                            lealert=1;
                        }

                        if(reading2<0.11){
                            speed=0;
                            ralert=1;
                        }


                        for(int i=0; i<2;i++){


                                 reading=IRData->devices[i].reading;



                                 if(i==0){
                                          left=IRData->devices[0].reading;
                                          //RDK_DEBUG_PRINTF("left = %f", left);
                                 }
                                 if (reading<0.11){
                                          speed=0;
                                          lealert=1;
                                          //Jog=deg2rad(-15);

                                          //if(IRData->devices[1].reading>0.17){
                                             // Jog=0;
                                          //}
                                          break;
                                 }
                        }



                        for(int i=2; i<3;i++){

                                 reading=IRData->devices[i].reading;


                                 if(i==2){
                                          right=IRData->devices[4].reading;
                                          //RDK_DEBUG_PRINTF("right = %f", right);
                                 }

                                 if (reading<0.11){
                                          speed=0;
                                          ralert=1;
                                          //Jog=deg2rad(15);
                                          //if(IRData->devices[1].reading>0.17){
                                            //  Jog=0;
                                          //}

                                          break;
                                 }

                        }

                        for(int i=3; i<4;i++){

                                reading=IRData->devices[i].reading;
                                RDK_DEBUG_PRINTF("deviceright[%i] = %f", i, reading);

                                 //if(i==2){
                                          //right=IRData->devices[4].reading;
                                          //RDK_DEBUG_PRINTF("right = %f", right);
                                 //}

                                 if (reading<0.12){
                                        speed=0.1;
                                        Jog=0;
                                        break;
                                 }

                        }

                        for(int i=4; i<5;i++){

                                 reading=IRData->devices[i].reading;
                                RDK_DEBUG_PRINTF("deviceright[%i] = %f", i, reading);

                                 //if(i==2){
                                          //right=IRData->devices[4].reading;
                                          //RDK_DEBUG_PRINTF("right = %f", right);
                                 //}

                                 if (reading<0.12){
                                          speed=0.1;
                                          Jog=0;
                                          break;
                                 }

                        }

                        if(lealert==1){
                                 Jog=deg2rad(-15);
                        }else if(ralert==1){
                                 Jog=deg2rad(15);
                        }



			session->setDouble(PROPERTY_DESIRED_SPEED, speed);
			session->setDouble(PROPERTY_DESIRED_JOG, Jog);

                        delete IRData;
		SESSION_END_CATCH_TERMINATE(session)
	}
}

// implement this if you need to force the exec to go out of the loop
// if the thread may be waiting not for the session->wait() semaphore:
// on closing, the main thread will set the exiting variables, call this exitRequested()
// function and then signal the session semaphores
// void ControllerModule::exitRequested() { }

// implement this if you need to clean up things after the exec has exited
// void ControllerModule::cleanup() { }

// void ControllerModule::asyncAgentCmd(cstr cmd)
// {
//	SESSION_TRY_START(asyncSession)
//	// here you can parse 'cmd'
//	SESSION_END_CATCH_TERMINATE(asyncSession)
// }

MODULE_FACTORY(ControllerModule);

}} // namespace
