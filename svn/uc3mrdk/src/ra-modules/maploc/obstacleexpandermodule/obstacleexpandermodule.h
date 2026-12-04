#ifndef RDK2_MODULE_OBSTACLEEXPANDERMODULE
#define RDK2_MODULE_OBSTACLEEXPANDERMODULE

#include <rdkcore/modules/module.h>
#include <rdkcore/rmaps/rmapimage.h>
#include <rdkcore/rgraphics/rc8set.h>
#include <limits.h>

namespace RDK2 { namespace RAgent {

using namespace RDK2::RMaps;
using namespace RDK2::RGraphics;
using namespace RDK2::Geometry;

class ObstacleExpanderModule : public Module {
public:
	ObstacleExpanderModule() : eGrid(0), eGridWidth(0), eGridHeight(0), curExpansionSize(0.) { }
	virtual ~ObstacleExpanderModule() { }

	bool initConfigurationProperties();
	bool init();
	void exec();

private:
	struct EGridCell {
		EGridCell() : isCenter(false), depth(UINT_MAX) { }
		bool isCenter;
		unsigned int depth;
	};

	EGridCell** eGrid;	// FIXME attenzione agli overflow sugli unsigned int
	uint eGridWidth, eGridHeight;

	vector<int> obstDisk;
	double curExpansionSize;

private:
	void syncWholeMap() throw (SessionException);
	void updateWholeEGrid(RMapImage* sMap, RMapImage* eMap, RC8Set* obstColSet, double expansionSize);
	void createObstDisk(double radius, RMapImage* map);
	bool updateBmpCell(const Point2i& pos, bool obst, RMapImage* sMapImage, RMapImage* eMapImage);
	vector<Point2i> putObstDisk(const Point2i& pos, bool obst, RMapImage* sMapImage, RMapImage* eMapImage);
};

}} // namespace

#endif
