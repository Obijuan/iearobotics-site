#ifndef RDK2_MODULE_GMINCREMENTALSCANMATCHERMODULE
#define RDK2_MODULE_GMINCREMENTALSCANMATCHERMODULE

#include <deque>

#include <scanmatcher/scanmatcherprocessor.h>

#include <rdkcore/modules/module.h>
#include <rdkcore/rsensordata/rlaserdata.h>
#include <rdkcore/rsensordata/rodometrydata.h>
#include <rdkcore/rsensordata/rsonardata.h>
#include <rdkcore/rmaps/rmapimage.h>

// data queues
#define PROPERTY_IN_DATA_QUEUE "in/dataQueue"
#define PROPERTY_OUT_DATA_QUEUE "out/dataQueue"

// estimated pose
#define PROPERTY_ESTIMATED_POSE "out/estimatedPose"

// bypass the scanmatcher
#define PROPERTY_BYPASS_SCANMATCHER "params/bypassScanMatcher"

// initial pose
/* :WARNING:10/12/2010 06:45:24 PM:LM: disabled since official gmapping doesn't have resetPose() */
#if 0
#define PROPERTY_INITIAL_POSE "params/initialPose"
#endif
#define PROPERTY_USE_INITIAL_ODOMETRY "params/useInitialOdometry"

// processor constructor parameters
#define PROPERTY_PROCESSOR_MAP_SIZE_X             "params/processor/mapSizeX"
#define PROPERTY_PROCESSOR_MAP_SIZE_Y             "params/processor/mapSizeY"
#define PROPERTY_PROCESSOR_MAP_DELTA              "params/processor/mapDelta"

// commands
#define PROPERTY_CMD_RELOAD_PARAMETERS      "cmds/reloadParameters"
/* :WARNING:10/12/2010 06:45:24 PM:LM: disabled since official gmapping doesn't have resetPose() */
#if 0
#define PROPERTY_CMD_RESET_POSE             "cmds/resetPose"
#endif
#define PROPERTY_CMD_RESTART_ALL            "cmds/restartAll"

// scan matcher properties
#define PROPERTY_LIKELIHOOD_SKIP               "params/matcher/likelihoodSkip"
#define PROPERTY_GENERATE_MAP                  "params/matcher/generateMap"
#define PROPERTY_ENLARGE_STEP                  "params/matcher/enlargeStep"
#define PROPERTY_FREE_CELL_RATIO               "params/matcher/freeCellRatio"
#define PROPERTY_INITIAL_BEAMS_SKIP            "params/matcher/initialBeamsSkip"
#define PROPERTY_FULLNESS_THRESHOLD            "params/matcher/fullnessThreshold"
#define PROPERTY_LINEAR_ODOMETRY_RELIABILITY   "params/matcher/linearOdometryReliability"
#define PROPERTY_ANGULAR_ODOMETRY_RELIABILITY  "params/matcher/angularOdometryReliability"
#define PROPERTY_USABLE_RANGE	               "params/matching/usableRange"
#define PROPERTY_LASER_MAX_RANGE               "params/matching/laserMaxRange"
#define PROPERTY_GAUSSIAN_SIGMA                "params/matching/gaussianSigma"
#define PROPERTY_KERNEL_SIZE	               "params/matching/kernelSize"
#define PROPERTY_OPT_ANGULAR_DELTA             "params/matching/optAngularDelta"
#define PROPERTY_OPT_LINEAR_DELTA              "params/matching/optLinearDelta"
#define PROPERTY_OPT_RECURSIVE_ITERATIONS      "params/matching/optRecursiveIterations"
#define PROPERTY_REG_SCORE                     "params/registration/regScore"
#define PROPERTY_CRIT_SCORE                    "params/registration/critScore"

// other params
#define PROPERTY_LINEAR_UPDATE                 "params/linearUpdate"
#define PROPERTY_ANGULAR_UPDATE                "params/angularUpdate"

// initial map
#define PROPERTY_INITIAL_MAP "in/initialMap"
#define PROPERTY_USE_INITIAL_MAP "params/useInitialMap"

namespace RDK2 { namespace RAgent {

using namespace RDK2::RSensorData;

class GmIncrementalScanMatcherModule : public Module {
public:
	GmIncrementalScanMatcherModule() : processor(0) { }
	virtual ~GmIncrementalScanMatcherModule() { }

	bool initConfigurationProperties();

	bool init();
	void exec();
	void cleanup();

protected:
	GMapping::ScanMatcherProcessor* processor;
	GMapping::SensorMap sensorMap;
	
	void createProcessor();
	void flushParameters(bool bypassScanMatcher = false);
	void setInitialPose();
	
	void computeSensorMap(const RLaserData* rld);
};

}} // namespace

#endif
