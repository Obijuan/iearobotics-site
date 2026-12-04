#define MODULE_NAME "AcelerometerLocModule"

#include "acelerometerlocmodule.h"
#include "acelerometerlocmodule_names.h"

#include <rdkcore/robot/robotmodule.h>
#include <rdkcore/logging/logging.h>
#include <rdkcore/ns.h>
#define LOGGING_MODULE MODULE_NAME

namespace RDK2 { namespace RAgent {

bool AcelerometerLocModule::initConfigurationProperties()
{
	SESSION_TRY_START(session)

		Common::createDefaultProperties(session, true);
		
		session->createDouble(PROPERTY_ACELEROMETER_X, "Value of axis X", RDouble::M_SEC,0);
		session->setVolatile(PROPERTY_ACELEROMETER_X);
		session->createDouble(PROPERTY_ACELEROMETER_Y, "Value of axis Y", RDouble::M_SEC,0);
		session->setVolatile(PROPERTY_ACELEROMETER_Y);
		session->createDouble(PROPERTY_ACELEROMETER_Z, "Value of axis Z", RDouble::M_SEC,0);
		session->setVolatile(PROPERTY_ACELEROMETER_Z);
		
		session->createPose(PROPERTY_OUT_ACELEROMETER_ESTIMATED_POSE, "IR Estimated Pose", Point2od(0., 0., 0.));


	SESSION_END(session)
	return true;
	SESSION_CATCH_TERMINATE(session)
	return false;
}

// bool AcelerometerLocModule::initInterfaceProperties() { }

bool AcelerometerLocModule::init()
{

	SESSION_TRY_START(session)

		session->listenToTimer(500.);
	SESSION_END(session)
	return true;
	SESSION_CATCH_TERMINATE(session)
	return false;
}

void AcelerometerLocModule::exec()
{
	while (session->wait(), !exiting) {
		SESSION_TRY_START(session)
			RDK_DEBUG_PRINTF("I'm '%s', I will do something", getModuleName().c_str());
		SESSION_END_CATCH_TERMINATE(session)
	}
}



MODULE_FACTORY(AcelerometerLocModule);

}} 
