#define MODULE_NAME "CorridorRunnerMNModule"

#include "corridorrunnermnmodule.h"
#include "corridorrunnermnmodule_names.h"

#include <rdkcore/robot/robotmodule.h>
#include <rdkcore/logging/logging.h>
#include <rdkcore/rsensordata/rlaserdata.h>
#include <rdkcore/ns.h>
#define LOGGING_MODULE MODULE_NAME

namespace RDK2 { namespace RAgent {

bool CorridorRunnerMNModule::initConfigurationProperties()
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
  session->createDouble(PROPERTY_ANGLE, "Where do you read laser data", RDouble::RAD, deg2rad(35));
  session->createDouble(PROPERTY_MIN_DISTANCE, "Minimum distance between the robot and an object",  RDouble::M, 1);
  SESSION_END(session)
  return true;
  SESSION_CATCH_TERMINATE(session)
  return false;	
}

// bool CorridorRunnerMNModule::initInterfaceProperties() { }

bool CorridorRunnerMNModule::init()
{
	// in the init() function you should initialize everything your module needs (drivers initialization,
	// sockets, and so on); all modules wait for all init() before they start
	SESSION_TRY_START(session)
		// here you can declare the events you are waiting in the main exec() loop,
		// for example:
                session->listenToTimer(100);
	SESSION_END(session)
	return true;
	SESSION_CATCH_TERMINATE(session)
	return false;
}

void CorridorRunnerMNModule::exec()
{
    while (session->wait(), !exiting) {
	SESSION_TRY_START(session)


      double proportional = session->getDouble(PROPERTY_PROPORTIONAL_ACTION);
      double speed = session->getDouble(PROPERTY_CONTROL_SPEED);
      double angle = session->getDouble(PROPERTY_ANGLE);
      session->lock(PROPERTY_LASER_DATA, HERE);
      RLaserData* laserData = session->getObjectAsL<RLaserData>(PROPERTY_LASER_DATA);

      double Speed=session->getDouble(PROPERTY_CONTROL_SPEED);
      double Jog=0;
      int numvalues;
      double valueRight, valueLeft;
      double maxValueRight = 0;
      double maxValueLeft = 0;
      int yRight, yLeft;
      bool left = false;
      bool right = false;

      numvalues = laserData->points.size();

      for (int i=0; i<(numvalues/2); i++){
          valueRight = laserData->points[i].reading;
          if(valueRight <= session->getDouble(PROPERTY_MIN_DISTANCE)){
              right = true;
              Speed = 0;
              if (valueRight > maxValueRight){
                maxValueRight = valueRight;
                yRight = i;
              }
              /*if(laserData->points[i].theta <= 0){
                  Jog = deg2rad (30);
              }else {
                  Jog = deg2rad (-30);
             }*/
            //break;
          }
      }

      for (int i=numvalues/2; i<numvalues; i++){
          valueLeft=laserData->points[i].reading;
          if(valueLeft <= session->getDouble(PROPERTY_MIN_DISTANCE)){
              Speed = 0;
              left = true;
              if (valueLeft > maxValueLeft){
                maxValueLeft = valueLeft;
                yLeft = i;
              }
              /*if(laserData->points[i].theta <= 0){
                  Jog = deg2rad (30);
              }else {
                  Jog = deg2rad (-30);
             }*/
            //break;
          }

          if (right && !left) {
               Jog = deg2rad (15);
          } else if (!right && left) {
              Jog = deg2rad (-15);
          } else if (right && left){
              if (maxValueLeft > maxValueRight){
                Jog = deg2rad (yLeft - 90);
              }
              else {
                Jog = deg2rad (90 - yRight);
             }

          }
      }

      session->unlock(PROPERTY_LASER_DATA);
        //RLaserData* laserData = session->getObjectCloneAs<RLaserData>(PROPERTY_LASER_DATA);
                    // control code using laserData here
                    //delete laserData;*/
      session->setDouble (PROPERTY_DESIRED_SPEED, Speed);
      session->setDouble (PROPERTY_DESIRED_JOG, Jog);
      SESSION_END_CATCH_TERMINATE(session)
   }
}

// implement this if you need to force the exec to go out of the loop
// if the thread may be waiting not for the session->wait() semaphore:
// on closing, the main thread will set the exiting variables, call this exitRequested()
// function and then signal the session semaphores
// void CorridorRunnerMNModule::exitRequested() { }

// implement this if you need to clean up things after the exec has exited
// void CorridorRunnerMNModule::cleanup() { }

// void CorridorRunnerMNModule::asyncAgentCmd(cstr cmd)
// {
//	SESSION_TRY_START(asyncSession)
//	// here you can parse 'cmd'
//	SESSION_END_CATCH_TERMINATE(asyncSession)
// }

MODULE_FACTORY(CorridorRunnerMNModule);

}} // namespace
