#define MODULE_NAME "ContargetModule"

#include "contargetmodule.h"
#include "contargetmodule_names.h"
#include <rdkcore/rsensordata/rlaserdata.h>
#include <rdkcore/rsensordata/rsonardata.h>

#include <rdkcore/robot/robotmodule.h>
#include <rdkcore/logging/logging.h>
#include <rdkcore/ns.h>
#include <rdkcore/rmaps/ritemonmapvector.h>
#include <rdkcore/rmaps/rline2donmap.h>

#define LOGGING_MODULE MODULE_NAME

namespace RDK2 { namespace RAgent {

bool ContargetModule::initConfigurationProperties()
{
	SESSION_TRY_START(session)
		// put false in the second parameter if you want the module disabled for default
		// add a third parameter valued false if you don't want the state property
		Common::createDefaultProperties(session, true);
		
		session->createStorage("RSonarData", PROPERTY_SONAR_DATA, "Sonar data (please link)");
		session->createStorage("RSonarData", PROPERTY_IR_DATA, "IR data (please link)");
		session->createStorage("RSonarData", PROPERTY_ir_DATA, "ir data (please link)");
  		session->createDouble(PROPERTY_DESIRED_SPEED, "Desired speed of the robot (please link to the robot)", RDouble::M_SEC, 0.01);
  		session->createDouble(PROPERTY_DESIRED_JOG, "Desired jog of the robot (please link to the robot)", RDouble::RAD_SEC, 0.0);
		session->createDouble(PROPERTY_PROPORTIONAL_ACTION, "Proportional movement in direction regulator", RDouble::M, 0.1);
  		session->createDouble(PROPERTY_CONTROL_SPEED, "Initial speed of the robot", RDouble::M, 0.3);
  		session->createDouble(PROPERTY_REDUCE_SPEED, "Parameter to reduce speed", RDouble::M, 0.0);
  		session->createDouble(PROPERTY_ANGLE, "Where do you read laser data", RDouble::M, 35);
		session->createPose(PROPERTY_TARGET_DATA, "Posession of the target (please link)", Point2od(0,0,0));
		session->createPose(PROPERTY_POSE, "Possesion of the robot (please link)",Point2od(0,0,0));
                session->createDouble(PROPERTY_SONAR_PROPORTIONAL, "Proportional parameter for sonar vector", RDouble::REAL, 1.0);
                session->createDouble(PROPERTY_IR_PROPORTIONAL, "Proportional parameter for IR vector", RDouble::REAL, 1.0);
                session->createDouble(PROPERTY_ir_PROPORTIONAL, "Proportional parameter for ir vector", RDouble::REAL, 1.0);
                session->createDouble(PROPERTY_TARGET_PROPORTIONAL, "Proportional parameter for target vector", RDouble::REAL, 1.0);
                session->createBool(PROPERTY_VISUAL_DEBUG, "Enable visual Debug", false);
                session->createVector<RItemOnMap>(PROPERTY_VISUAL_VECTOR, "Resulting force vector");


	SESSION_END(session)
	return true;
	SESSION_CATCH_TERMINATE(session)
	return false;
}

// bool ContargetModule::initInterfaceProperties() { }

bool ContargetModule::init()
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

void ContargetModule::exec()
{
	while (session->wait(), !exiting) {
		SESSION_TRY_START(session)
                        RSonarData* sonarData = session->getObjectCloneAs<RSonarData>(PROPERTY_SONAR_DATA);
                        RSonarData* IRData = session->getObjectCloneAs<RSonarData>(PROPERTY_IR_DATA);
                        RSonarData* irData = session->getObjectCloneAs<RSonarData>(PROPERTY_ir_DATA);

                Point2d sum;


                Point2od ropose= session->getPose(PROPERTY_POSE);
                Point2d realtarpose= session->getPose(PROPERTY_TARGET_DATA);

                Point2d tarpose = realtarpose-ropose;

                double speed = session->getDouble(PROPERTY_CONTROL_SPEED);

                double angle = session->getDouble(PROPERTY_ANGLE);

                double ksonar = session->getDouble(PROPERTY_SONAR_PROPORTIONAL);
                double kIR = session->getDouble(PROPERTY_IR_PROPORTIONAL);
                double kir = session->getDouble(PROPERTY_ir_PROPORTIONAL);
                double ktar = session->getDouble(PROPERTY_TARGET_PROPORTIONAL);

                double devices, Jog;

                double sonardevices=sonarData->devices.size();
                double IRdevices=IRData->devices.size();
                double irdevices=irData->devices.size();

                Point2d forces(0,0);

                if (session->getBool(PROPERTY_VISUAL_DEBUG)){

                    session->lock(PROPERTY_VISUAL_VECTOR, HERE);

                    Vector <RItemOnMap>* forceVector = session->getObjectAsL<RItemOnMapVector>(PROPERTY_VISUAL_VECTOR);
                    forceVector->clear();

                for(int i=0; i<sonardevices;i++){
                    if(sonarData->devices[i].devicePose.theta>0 && sonarData->devices[i].devicePose.theta< 180){
                        double sonarforcex = ksonar/sonarData->devices[i].reading*cos(sonarData->devices[i].devicePose.theta+ropose.theta);
                        double sonarforcey = ksonar/sonarData->devices[i].reading*sin(sonarData->devices[i].devicePose.theta+ropose.theta);
                        //double sonarforcetheta = sonarData->devices[i].devicePose.theta+ropose.theta;
                        Point2d forcesonar (-sonarforcex, -sonarforcey);

                        forces += forcesonar;

                        RLine2dOnMap* mivectorsonar = new RLine2dOnMap(ropose.x, ropose.y, ropose.x+forcesonar.x, ropose.y+forcesonar.y, RGB_BLUE, 1);
                        forceVector->push_back(mivectorsonar);
                    }
                }




                for(int i=0; i<IRdevices;i++){
                    if(sonarData->devices[i].devicePose.theta>0 && sonarData->devices[i].devicePose.theta< 180){
                        double IRforcex = kIR/IRData->devices[i].reading*cos(IRData->devices[i].devicePose.theta+ropose.theta);
                        double IRforcey = kIR/IRData->devices[i].reading*sin(IRData->devices[i].devicePose.theta+ropose.theta);
                        //double IRforcetheta = IRData->devices[i].devicePose.theta+ropose.theta;
                        Point2d forceIR (-IRforcex, -IRforcey);
                        //RDK_DEBUG_PRINTF(" x %f  y %f = angle %f ",IRforcex, IRforcey, rad2deg(IRforcetheta));

                        forces += forceIR;

                        RLine2dOnMap* mipose = new RLine2dOnMap(ropose.x, ropose.y, ropose.x+forceIR.x, ropose.y+forceIR.y, RGB_GREEN, 1);
                        forceVector->push_back(mipose);
                    }
                }

                for(int i=0; i<irdevices;i++){
                    if(sonarData->devices[i].devicePose.theta>0 && sonarData->devices[i].devicePose.theta< 180){
                        double irforcex = kir/irData->devices[i].reading*cos(irData->devices[i].devicePose.theta + ropose.theta);
                        double irforcey = kir/irData->devices[i].reading*sin(irData->devices[i].devicePose.theta + ropose.theta);
                        //double irforcetheta = irData->devices[i].devicePose.theta+ropose.theta;
                        Point2d forceir (-irforcex, -irforcey);
                        forces += forceir;
                        RLine2dOnMap* mivector = new RLine2dOnMap(ropose.x, ropose.y, ropose.x+forceir.x, ropose.y+forceir.y, RGB_RED, 1);
                        forceVector->push_back(mivector);
                    }
                }


                RLine2dOnMap* miposetot = new RLine2dOnMap(ropose.x, ropose.y, ropose.x+forces.x, ropose.y+forces.y, RGB_YELLOW, 1);
                forceVector->push_back(miposetot);

                sum = realtarpose + forces;

                    RLine2dOnMap* vector2 = new RLine2dOnMap(ropose.x, ropose.y, realtarpose.x, realtarpose.y, RGB_ORANGE, 1);
                    forceVector->push_back(vector2);

                    RLine2dOnMap* vector3 = new RLine2dOnMap(ropose.x, ropose.y, sum.x, sum.y, RGB_WHITE, 1);
                    forceVector->push_back(vector3);

                    session->unlock(PROPERTY_VISUAL_VECTOR);
                    session->valueChanged(PROPERTY_VISUAL_VECTOR);

                }



                //RDK_DEBUG_PRINTF("rpose:%f tpose:%f", ropose.x, tarpose.x);
		
                double rangle= ropose.thetaWith(sum);
                double correction= ropose.theta-rangle;


                if (correction < 0) correction += deg2rad(360);
                if (correction > deg2rad(360)) correction -= deg2rad(360);

                 //RDK_DEBUG_PRINTF("Theta with %f, correction %f", rad2deg(angle), rad2deg(correction));

                if(correction>deg2rad(10) && correction < deg2rad(180)){
                        speed=0;
                        Jog=deg2rad(-10);
                        //double jog_control = correction/deg2rad(10);
                        //if (jog_control > deg2rad(15)) jog_control=deg2rad(15);
                        //Jog=-deg2rad(jog_control);

                }else if(correction<deg2rad(350) && correction>=deg2rad(180)) {
                    //double jog_control = correction/deg2rad(10);
                    //if (jog_control > deg2rad(15)) jog_control=deg2rad(15);
                    //Jog=deg2rad(jog_control);
                    Jog=deg2rad(10);
                    speed=0;
                }

		double dist= ropose.distTo(tarpose);
		
		if(dist<0.5){
                        speed=0;
                        Jog=0;
		}



		session->setDouble(PROPERTY_DESIRED_SPEED, speed);
		session->setDouble(PROPERTY_DESIRED_JOG, Jog);
		
		delete IRData;
		delete irData;
                delete sonarData;
		SESSION_END_CATCH_TERMINATE(session)
	}
}

// implement this if you need to force the exec to go out of the loop
// if the thread may be waiting not for the session->wait() semaphore:
// on closing, the main thread will set the exiting variables, call this exitRequested()
// function and then signal the session semaphores
// void ContargetModule::exitRequested() { }

// implement this if you need to clean up things after the exec has exited
// void ContargetModule::cleanup() { }

// void ContargetModule::asyncAgentCmd(cstr cmd)
// {
//	SESSION_TRY_START(asyncSession)
//	// here you can parse 'cmd'
//	SESSION_END_CATCH_TERMINATE(asyncSession)
// }

MODULE_FACTORY(ContargetModule);

}} // namespace
