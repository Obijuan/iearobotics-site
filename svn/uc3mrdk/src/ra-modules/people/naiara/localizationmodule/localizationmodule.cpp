#define MODULE_NAME "LocalizationModule"

#include "localizationmodule.h"
#include "localizationmodule_names.h"

#include <rdkcore/robot/robotmodule.h>
#include <rdkcore/logging/logging.h>
#include <rdkcore/ns.h>
#define LOGGING_MODULE MODULE_NAME

namespace RDK2 { namespace RAgent {

bool LocalizationModule::initConfigurationProperties()
{
	SESSION_TRY_START(session)

		Common::createDefaultProperties(session, true);

		session->createPose(PROPERTY_IN_IR_ESTIMATED_POSE, "IR Estimated Pose", Point2od(0., 0., 0.));
		session->createPose(PROPERTY_IN_ACELEROMETER_ESTIMATED_POSE, "Acelerometer Estimated Pose", Point2od(0., 0., 0.));
		session->createPose(PROPERTY_OUT_ESTIMATED_POSE, "Estimated Pose", Point2od(0., 0., 0.));

	SESSION_END(session)
	return true;
	SESSION_CATCH_TERMINATE(session)
	return false;
}

bool LocalizationModule::init()
{

	SESSION_TRY_START(session)

		session->listenToTimer(500.);
		
	SESSION_END(session)
	return true;
	SESSION_CATCH_TERMINATE(session)
	return false;
}

void LocalizationModule::exec()
{
	while (session->wait(), !exiting) {
		SESSION_TRY_START(session)

		// Lee la posicion estimada por el IR
		//Point2od irPose = get...(PROPERTY_IN_IR_ESTIMATED_POSE);
		
		// Lee la posicion estimada por el acelerómetro
		//Point2od acPose = get...(PROPERTY_IN_ACELEROMETER_ESTIMATED_POSE);
		
		// Calcula la posicion estimada total
		// Point2od estPose = computeEstimatedPose (irPose, acPose);
		
		// Modifica el valor de la poscion estimada actual
		// session->setPose(PROPERTY_OUT_ESTIMATED_POSE, estPose);
		

		SESSION_END_CATCH_TERMINATE(session)
	}
}

// Point2od LocalizationModule::computeEstimatedPose (Point2od iP, Point2od aP) { }

MODULE_FACTORY(LocalizationModule);

}} 
