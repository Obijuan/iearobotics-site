#define MODULE_NAME "ObstacleExpanderModule"

#include <rdkcore/rgraphics/rc8set.h>
#include <rdkcore/rmaps/rmapimagediffpoints.h>
#include <rdkcore/robot/robotmodule.h>
#include <rdkcore/logging/logging.h>
#define LOGGING_MODULE MODULE_NAME

#include "obstacleexpandermodule.h"

#define PROPERTY_SOURCE_MAP "in/map"
#define PROPERTY_EXPANDED_OBSTACLE_MAP "out/map"
#define PROPERTY_EXPANSION_SIZE "params/expansionSize"
#define PROPERTY_OBSTACLE_COLOR_SET "params/obstacleColorSet"
#define PROPERTY_CMD_RESYNC_WHOLE_MAP "cmds/resyncWholeMap"

// #define DEBUG_THIS
#ifdef DEBUG_THIS
#define DOUT(a, args...) RDK_DEBUG_PRINTF(a, ## args)
#else
#define DOUT(a, args...)
#endif

namespace RDK2 { namespace RAgent {

using namespace RMaps;
using namespace RGraphics;

bool ObstacleExpanderModule::initConfigurationProperties()
{
	SESSION_TRY_START(session)
		Common::createDefaultProperties(session, true);
		session->createMap(PROPERTY_SOURCE_MAP, "Source map", 0., 0., 0., 10., 10, 10);
		session->createMap(PROPERTY_EXPANDED_OBSTACLE_MAP, "Expanded obstacle map", 0., 0., 0., 10., 10, 10);
		session->createDouble(PROPERTY_EXPANSION_SIZE, "Expansion size", RDouble::M, .3);
		session->createStorage("RC8Set", PROPERTY_OBSTACLE_COLOR_SET, "Obstacle color set", new RC8Set(C8Obstacle));
		session->createBool(PROPERTY_CMD_RESYNC_WHOLE_MAP, "Resync the whole map");
	SESSION_END(session)
	return true;
	SESSION_CATCH_TERMINATE(session)
	return false;
}

bool ObstacleExpanderModule::init()
{
	SESSION_TRY_START(session)
		session->listen(PROPERTY_CMD_RESYNC_WHOLE_MAP);
		session->listen(PROPERTY_SOURCE_MAP);
		session->storageSubscribeDiffs(PROPERTY_SOURCE_MAP);
//		session->listenToTimer(2000.);
	SESSION_END(session)
	return true;
	SESSION_CATCH_TERMINATE(session)
	return false;
}

void ObstacleExpanderModule::exec()
{
	//TimerR resyncTimer;
	while (session->wait(), !exiting) {
		SESSION_TRY_START(session)
			double expansionSize = session->getDouble(PROPERTY_EXPANSION_SIZE);
			bool mapHasChangedGeometry = false;
			session->lock(PROPERTY_SOURCE_MAP, HERE);
			session->lock(PROPERTY_EXPANDED_OBSTACLE_MAP, HERE);
			RMapImage* sourceMap = session->getObjectAsL<RMapImage>(PROPERTY_SOURCE_MAP);
			RMapImage* exobstMap = session->getObjectAsL<RMapImage>(PROPERTY_EXPANDED_OBSTACLE_MAP);
			mapHasChangedGeometry = !sourceMap->sameGeometry(exobstMap);
			/*RDK_DEBUG_PRINTF("%.2f %.2f, %.2f %.2f, %.2f %.2f, %.2f %.2f, %d %d -> %d",
				sourceMap->x, exobstMap->x,
				sourceMap->y, exobstMap->y,
				sourceMap->theta, exobstMap->theta,
				sourceMap->getRealWidth(), exobstMap->getRealWidth(),
				sourceMap->image->getHeight(), exobstMap->image->getHeight(),
				mapHasChangedGeometry);*/
			session->unlock(PROPERTY_EXPANDED_OBSTACLE_MAP);
			session->unlock(PROPERTY_SOURCE_MAP);
			
			if (mapHasChangedGeometry || expansionSize != curExpansionSize
			|| session->getBool(PROPERTY_CMD_RESYNC_WHOLE_MAP)) {
				RDK_DEBUG_PRINTF("Map geometry has changed or there has been "
					"a resync request: syncing whole map");
				TimerT tmr;
				syncWholeMap();
				session->diffsFreeze(PROPERTY_SOURCE_MAP);	// FIXME
				RDK_DEBUG_PRINTF("Maps syncronized (%.3f seconds)", tmr.getSeconds());
				session->setBool(PROPERTY_CMD_RESYNC_WHOLE_MAP, false);
			}
			else {
				vector<Point2i> modifiedPoints;
				TimerT tmr;
				session->lock(PROPERTY_SOURCE_MAP, HERE);
				//DOUT("%.3f (after locking source map)", tmr.getSeconds());
				session->lock(PROPERTY_EXPANDED_OBSTACLE_MAP, HERE);
				//DOUT("%.3f (after locking expanded map)", tmr.getSeconds());
				RMapImage* sMapImage = session->getObjectAsL<RMapImage>(PROPERTY_SOURCE_MAP);
				RMapImage* eMapImage =
					session->getObjectAsL<RMapImage>(PROPERTY_EXPANDED_OBSTACLE_MAP);
				vector<const RDK2::Object*> v = session->diffsFreeze(PROPERTY_SOURCE_MAP);
				//DOUT("%.3f (after diff freezing)", tmr.getSeconds());
				RC8Set* obstColSet = session->getObjectCloneAs<RC8Set>(PROPERTY_OBSTACLE_COLOR_SET);
				for (size_t i = 0; i < v.size(); i++) {
					const RMapImageDiffPoints* dp = dynamic_cast<const RMapImageDiffPoints*>(v[i]);
					if (dp) {
						for (size_t j = 0; j < dp->imageDiffPoints->points.size(); j++) {
							bool isObst = obstColSet->contains(dp->imageDiffPoints->colorsC8[j]);
							vector<Point2i> mp =
								putObstDisk(dp->imageDiffPoints->points[j],
								isObst, sMapImage, eMapImage);
							//modifiedPoints.insert(modifiedPoints.end(), mp.begin(), mp.end());
						}
					}
				}
				delete obstColSet;
				//DOUT("%.3f (after processing %u points)", tmr.getSeconds(), v.size());
				/*session->declareDiffL(PROPERTY_EXPANDED_OBSTACLE_MAP,
					new RMapImageDiffPoints(eMapImage, modifiedPoints));*/
				//DOUT("%.3f (after declaring diff)", tmr.getSeconds());
				session->unlock(PROPERTY_EXPANDED_OBSTACLE_MAP);
				//DOUT("%.3f (after unlocking expanded map)", tmr.getSeconds());
				session->unlock(PROPERTY_SOURCE_MAP);
				//DOUT("%.3f (after unlocking source map)", tmr.getSeconds());
				session->valueChanged(PROPERTY_EXPANDED_OBSTACLE_MAP);
				//DOUT("%.3f (after valuechanging)", tmr.getSeconds());
			}
		SESSION_END_CATCH_TERMINATE(session)
	}
}

void ObstacleExpanderModule::syncWholeMap() throw (SessionException)
{
	session->setObject(PROPERTY_EXPANDED_OBSTACLE_MAP,
		session->getObjectClone(PROPERTY_SOURCE_MAP));
	session->lock(PROPERTY_SOURCE_MAP, HERE);
	session->lock(PROPERTY_EXPANDED_OBSTACLE_MAP, HERE);
	RMapImage* smap = session->getObjectAsL<RMapImage>(PROPERTY_SOURCE_MAP);
	RMapImage* emap = session->getObjectAsL<RMapImage>(PROPERTY_EXPANDED_OBSTACLE_MAP);
	emap->image->setSizeAndType(smap->image->getWidth(), smap->image->getHeight(), smap->image->getType());
	emap->x = smap->x;
	emap->y = smap->y;
	emap->theta = smap->theta;
	RC8Set* obstColSet = session->getObjectCloneAs<RC8Set>(PROPERTY_OBSTACLE_COLOR_SET);
	updateWholeEGrid(smap, emap, obstColSet, session->getDouble(PROPERTY_EXPANSION_SIZE));
	delete obstColSet;
	session->unlock(PROPERTY_EXPANDED_OBSTACLE_MAP);
	session->unlock(PROPERTY_SOURCE_MAP);
}

void ObstacleExpanderModule::updateWholeEGrid(RMapImage* sMap,
	RMapImage* eMap, RC8Set* obstColSet, double expansionSize)
{
	createObstDisk(expansionSize, sMap);
	if (eGrid) {
		for (size_t i = 0; i < eGridWidth; i++) delete[] eGrid[i];
		delete[] eGrid;
	}

	eGridWidth = eMap->image->getWidth();
	eGridHeight = eMap->image->getHeight();

	eGrid = new EGridCell*[eGridWidth];
	for (size_t i = 0; i < eGridWidth; i++) eGrid[i] = new EGridCell[eGridHeight];

	vector<Point2i> black_points;
	
	for (int x = 0; x < eMap->image->getWidth(); x++) {
		for (int y = 0; y < eMap->image->getHeight(); y++) {
			eGrid[x][y].depth = UINT_MAX;		// i.e. "unknown"
			eGrid[x][y].isCenter = false;
			eMap->setPixelB(x,y,sMap->getPixelB(x,y));
			if (obstColSet->contains(sMap->getPixelB(x,y)))
				black_points.push_back(Point2i(x, y));
		}
	}
	/*RDK_DEBUG_PRINTF("Obstacle disk radius: %d, obstacle points: %d", 
		obstDisk.size(), black_points.size());*/
	
	if (black_points.size() > 100000) {	// FIXME
		RDK_ERROR_PRINTF("Too much obstacle points, aborting maps synchronization");
	}
	else {
		for (unsigned int i = 0; i < black_points.size(); i++) {
			putObstDisk(black_points[i], true, sMap, eMap);
		}
	}
	//RDK_DEBUG_PRINTF("Updated whole expansion grid", black_points.size());
}

void ObstacleExpanderModule::createObstDisk(double radius, RMapImage* map)
{
	int rad_b = map->world2buf(radius);
	if (rad_b == 0) rad_b = 1;
	obstDisk.clear();
	curExpansionSize = radius;
	for (int i = 0; i < rad_b; i++) {
		double i_norm = (rad_b-1==0?1:(double) i / (rad_b - 1));
		obstDisk.push_back((int) (cos(asin(i_norm)) * rad_b));
	}
}

bool ObstacleExpanderModule::updateBmpCell(const Point2i& pos,
	bool obst, RMapImage* sMapImage, RMapImage* eMapImage)
{
	bool b = false;
	int x = pos.x, y = pos.y;
	if (x >= 0 && y >= 0 && x < eMapImage->image->getWidth()
	&& y < eMapImage->image->getHeight()) {
		unsigned int old_value = eGrid[x][y].depth;
		if (eGrid[x][y].depth == UINT_MAX) eGrid[x][y].depth = 0;
		if (obst) eGrid[x][y].depth++;
		else {
			if (eGrid[x][y].depth > 0) eGrid[x][y].depth--;
		}
		//BYTE c = eMapImage->image->getPixels()[y][x];
		if ((old_value == 0 || old_value == UINT_MAX) && eGrid[x][y].depth > 0) {
			eMapImage->setPixelB(x,y,C8Obstacle);
			b = true;
		}
		else if ((old_value > 0 || old_value == UINT_MAX) && eGrid[x][y].depth == 0) {
			eMapImage->setPixelB(x,y,sMapImage->getPixelB(x,y));
			b = true;
		}
	}
	return b;
}

vector<Point2i> ObstacleExpanderModule::putObstDisk(const Point2i& pos,
	bool obst, RMapImage* sMapImage, RMapImage* eMapImage)
{
	vector<Point2i> modifiedPoints;
	int cx = pos.x, cy = pos.y;
	if ((cx >= 0) && (cy >= 0) && (cx < eMapImage->image->getWidth()) 
	&& (cy < eMapImage->image->getHeight())) {
		int rad_b = eMapImage->world2buf(curExpansionSize);
//		RDK_DEBUG_STREAM("rad_b = " << rad_b);

		if (obst) {
			// there's already an obst disk here
			if (eGrid[cx][cy].isCenter) return modifiedPoints;
			
			// put the obstacle disk
			// starts from the center, goes up and down
			for (int dy = 0; dy < rad_b; dy++) {
//				RDK_DEBUG_STREAM("dy = " << dy << "obstDisk[dy]" << obstDisk[dy]);
				int aax = (int) cx + obstDisk[dy];
				if (obstDisk[dy] == 0) aax = cx + 1;
				for (int x = cx - obstDisk[dy]; x < aax; x++) {
					Point2i pp(x, cy-dy);
//					RDK_DEBUG_STREAM("ppx = " << x << "ppy = " << cy-dy);

					if (updateBmpCell(pp, true, sMapImage, eMapImage))
						modifiedPoints.push_back(pp);
					if (dy) {
						pp.y = cy+dy;
						if (updateBmpCell(pp, true, sMapImage, eMapImage))
							modifiedPoints.push_back(pp);
					}
				}
			}
			eGrid[cx][cy].isCenter = true;
		}
		else {
			if (eGrid[cx][cy].isCenter) {	// if there's an obst disk
				for (int dy = 0; dy < rad_b; dy++) {
					for (int x = cx - obstDisk[dy]; x < (int) cx + obstDisk[dy]; x++) {
						Point2i pp(x, cy-dy);
						if (updateBmpCell(pp, false, sMapImage, eMapImage)) {
							modifiedPoints.push_back(pp);
						}
						if (dy) {
							pp.y = cy+dy;
							if (updateBmpCell(pp, false, sMapImage, eMapImage)) {
								modifiedPoints.push_back(pp);
							}
						}
					}
				}
				eGrid[cx][cy].isCenter = false;
			}
			else {
				if (eGrid[cx][cy].depth == 0 || eGrid[cx][cy].depth == UINT_MAX) {
					eMapImage->setPixelB(cx,cy,sMapImage->getPixelB(cx,cy));
					Point2i pp(cx, cy);
					//updateBmpCell(pp, false, sMapImage, eMapImage);
					modifiedPoints.push_back(pp);
				}
			}
		}
	}
	return modifiedPoints;
}

MODULE_FACTORY(ObstacleExpanderModule);

}} // namespace
