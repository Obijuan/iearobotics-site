#define MODULE_NAME "MapFromImageFileModule"

#include "mapfromimagefilemodule.h"

#include <rdkcore/robot/robotmodule.h>
#include <rdkcore/logging/logging.h>
#define LOGGING_MODULE MODULE_NAME

#include <cstdio>

#define PROPERTY_MAP "out/map"
#define PROPERTY_CMD_LOAD_IMAGE "cmds/loadImage"
#define PROPERTY_CMD_LOAD_IMAGE_FILENAME "params/imageFilename"
#define PROPERTY_MAP_X "in/mapX"
#define PROPERTY_MAP_Y "in/mapY"
#define PROPERTY_MAP_THETA "in/mapTheta"
#define PROPERTY_MAP_REAL_WIDTH "in/mapRealWidth"
#define PROPERTY_MAP_OCCUPIED "in/occupancyThreshold"
#define PROPERTY_MAP_EQUAL "in/equalityThreshold"

namespace RDK2 { namespace RAgent {

bool MapFromImageFileModule::initConfigurationProperties()
{
	SESSION_TRY_START(session)
		// put false in the second parameter if you want the module disabled for default
		// add a third parameter valued false if you don't want the state property
		Common::createDefaultProperties(session, true, false);
		session->createBool(PROPERTY_CMD_LOAD_IMAGE, "Load image map from file", false);
		session->setKeepThis(PROPERTY_CMD_LOAD_IMAGE);	// FIXME
		session->createString(PROPERTY_CMD_LOAD_IMAGE_FILENAME, "Image filename", "map.png");
		session->createMap(PROPERTY_MAP, "Map", 0., 0., 0., 5., 2, 2);
		session->createDouble(PROPERTY_MAP_X, "Position of (0,0) pixel - X component", RDouble::M, 0.);
		session->createDouble(PROPERTY_MAP_Y, "Position of (0,0) pixel - Y component", RDouble::M, 0.);
		session->createDouble(PROPERTY_MAP_THETA, "Position of (0,0) pixel - orientation", RDouble::RAD, 0.);
		session->createDouble(PROPERTY_MAP_REAL_WIDTH, "Map real width", RDouble::M, 0.);
		session->createDouble(PROPERTY_MAP_OCCUPIED, "Image occupancy threshold", RDouble::M, 0.5);
		session->createDouble(PROPERTY_MAP_EQUAL, "Image pixel equality threshold", RDouble::M, 0.1);
	SESSION_END(session)
	return true;
	SESSION_CATCH_TERMINATE(session)
	return false;
}


bool MapFromImageFileModule::init()
{
	SESSION_TRY_START(session)

		if (session->getBool(PROPERTY_CMD_LOAD_IMAGE)) {
			loadImage();
			session->setBool(PROPERTY_CMD_LOAD_IMAGE, false);
		}
		session->listenToTimer(500.);

	SESSION_END(session)
	return true;
	SESSION_CATCH_TERMINATE(session)
	return false;
}

void MapFromImageFileModule::loadImage() throw (SessionException)
{
	SESSION_TRY(session);

	string imageFilename = session->getString(PROPERTY_CMD_LOAD_IMAGE_FILENAME);
	RImage* image = new RImage(1, 1, RImage::C8);
	if (!(image->loadMagick(imageFilename,
					session->getDouble(PROPERTY_MAP_OCCUPIED),
					session->getDouble(PROPERTY_MAP_EQUAL)))) {
		RDK_ERROR_PRINTF("Cannot load file '%s'", imageFilename.c_str());
	}
	else {
		session->lock(PROPERTY_MAP, HERE);
			RMapImage *mapImage = session->getObjectAsL<RMapImage>(PROPERTY_MAP);
			delete mapImage->image;
			mapImage->image = image;
			mapImage->x = session->getDouble(PROPERTY_MAP_X);
			mapImage->y = session->getDouble(PROPERTY_MAP_Y);
			mapImage->theta = session->getDouble(PROPERTY_MAP_THETA);
			mapImage->realWidth = session->getDouble(PROPERTY_MAP_REAL_WIDTH);
			RDK_DEBUG_STREAM("Map loaded from file, position: (" << mapImage->x 
					<< "," << mapImage->y 
					<< "," << mapImage->realWidth << "), "
					<< "dimension: " << mapImage->image->getWidth()
					<< "x" << mapImage->image->getHeight());
		session->unlock(PROPERTY_MAP);
		
	}

	SESSION_CATCH_RETHROW(session);
}

void MapFromImageFileModule::exec()
{
	while (session->wait(), !exiting) {
		SESSION_TRY_START(session)
			if (session->getBool(PROPERTY_CMD_LOAD_IMAGE)) {
				loadImage();
				session->setBool(PROPERTY_CMD_LOAD_IMAGE, false);
			}
		SESSION_END_CATCH_TERMINATE(session)
	}
}

MODULE_FACTORY(MapFromImageFileModule);

}} // namespace
