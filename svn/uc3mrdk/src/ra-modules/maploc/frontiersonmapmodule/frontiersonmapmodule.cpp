#define MODULE_NAME "FrontiersOnMapModule"

#include <rdkcore/geometry/point2.h>
#include <rdkcore/geometry/walk_line.h>

#include <rdkcore/rmaps/rfrontiervector.h>
#include <rdkcore/robot/robotmodule.h>
#include <rdkcore/rmaps/rmapimage.h>
#include <rdkcore/rmaps/rmapimagediffpoints.h>
#include <rdkcore/rmaps/rfeatureonmapvector.h>
#include <rdkcore/logging/logging.h>
#define LOGGING_MODULE MODULE_NAME

#include "frontiersonmapmodule.h"

#define PROPERTY_MAP_1 "in/map1"
#define PROPERTY_MAP_2 "in/map2"
#define PROPERTY_FRONTIERS_1 "in/frontiers1"
#define PROPERTY_FRONTIERS_2 "in/frontiers2"
#define PROPERTY_OUT_MAP "out/map"
#define PROPERTY_REFRESH "cmds/refresh"

namespace RDK2 { namespace RAgent {

using namespace RDK2::RMaps;
using namespace RDK2::Geometry;

bool FrontiersOnMapModule::initConfigurationProperties()
{
	SESSION_TRY_START(session)	
		Common::createDefaultProperties(session, true, false);
		session->createEmptyMap(PROPERTY_MAP_1, "Main input map (please link)");
		session->createEmptyMap(PROPERTY_MAP_2, "Vision map (please link)");
		session->createMap(PROPERTY_OUT_MAP, "Output map", 0.,0.,0., 5., 200, 200);
		session->createBool(PROPERTY_REFRESH, "Insert frontiers on map", false);
		session->createVector<RFrontier>(PROPERTY_FRONTIERS_1, "Frontiers 1 (please link)");
		session->createVector<RFrontier>(PROPERTY_FRONTIERS_2, "Frontiers 2 (please link)");
	SESSION_END(session)
	return true;
	SESSION_CATCH_TERMINATE(session)
	return false;
}

bool FrontiersOnMapModule::init()
{
	SESSION_TRY_START(session)
		session->listenToTimer(1000);	// FIXME
		session->listen(PROPERTY_REFRESH);
	SESSION_END(session)
	return true;
	SESSION_CATCH_TERMINATE(session)
	return false;
}

void FrontiersOnMapModule::exec()
{
	TimerR tmr;
	while (session->wait(), !exiting) {
		SESSION_TRY_START(session)
		if (tmr.getSeconds() > 1.) { session->setBool(PROPERTY_REFRESH, true); tmr.start(); }
		if (session->getBool(PROPERTY_REFRESH)) {
			//Insert the frontiers on the map
			RMapImage* outMap = session->getObjectCloneAs<RMapImage>(PROPERTY_MAP_1);
			session->lock(PROPERTY_FRONTIERS_1,HERE);
			session->lock(PROPERTY_FRONTIERS_2,HERE);
			Vector<RFrontier>* frontierVector1 = session->getObjectAsL<RFrontierVector>(PROPERTY_FRONTIERS_1);
			Vector<RFrontier>* frontierVector2 = session->getObjectAsL<RFrontierVector>(PROPERTY_FRONTIERS_2);

			for (size_t i = 0; i < frontierVector1->size(); i++) {
				const RFrontier* frontier = dynamic_cast<const RFrontier*>((*frontierVector1)[i]);
				for (vector<Point2i>::const_iterator it = frontier->points.begin(); it != frontier->points.end(); ++it) {
					outMap->setPixelB(it->x,it->y,16); //RED //set the frontier red
					outMap->setPixelB(it->x,it->y,16); //RED //set the frontier green
					outMap->setPixelB(it->x,(it->y)-1,16); //RED //set the frontier green
					outMap->setPixelB((it->x)-1,(it->y)-1,16); //RED //set the frontier green
					outMap->setPixelB((it->x)-1,it->y,16); //RED //set the frontier green
				 }
			}

			for (size_t i = 0; i < frontierVector2->size(); i++) {
				const RFrontier* frontier = dynamic_cast<const RFrontier*>((*frontierVector2)[i]);
				for (vector<Point2i>::const_iterator it = frontier->points.begin(); it != frontier->points.end(); ++it) {
					outMap->setPixelB(it->x,it->y,4); //GREEN //set the frontier green
					outMap->setPixelB(it->x,(it->y)-1,4); //GREEN //set the frontier green
					outMap->setPixelB((it->x)-1,(it->y)-1,4); //GREEN //set the frontier green
					outMap->setPixelB((it->x)-1,it->y,4); //GREEN //set the frontier green
				}
			}
			
			session->unlock(PROPERTY_FRONTIERS_1);
			session->unlock(PROPERTY_FRONTIERS_2);

			session->lock(PROPERTY_MAP_2, HERE);
			RMapImage* vm = session->getObjectAsL<RMapImage>(PROPERTY_MAP_2);
			for (int y = 0; y < outMap->image->getHeight(); y++) {
				for (int x = 0; x < outMap->image->getWidth(); x++) {
					if (x < vm->image->getWidth() && y < vm->image->getHeight()) {
						if (vm->getPixelB(x,y) == RImage::C8White && outMap->getPixelB(x,y) == RImage::C8White)
							outMap->setPixelB(x,y,RImage::C8Green);
					}
				}
			}
			session->unlock(PROPERTY_MAP_2);

			session->setObject(PROPERTY_OUT_MAP, outMap);
			session->setBool(PROPERTY_REFRESH,false);
			
		}
		SESSION_END_CATCH_TERMINATE(session)
	}
}


MODULE_FACTORY(FrontiersOnMapModule);

}} // namespace
