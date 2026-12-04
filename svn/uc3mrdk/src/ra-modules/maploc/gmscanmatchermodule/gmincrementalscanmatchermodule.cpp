#define MODULE_NAME "GmIncrementalScanMatcherModule"

#include <iomanip>

#include <rdkcore/robot/robotmodule.h>
#include <rdkcore/logging/logging.h>
#define LOGGING_MODULE MODULE_NAME

#include "gmincrementalscanmatchermodule.h"

namespace RDK2 { namespace RAgent {

using namespace RDK2::Geometry;
using namespace RDK2::RGeometry;
using namespace RDK2::RPrimitive;
using namespace RDK2::RGraphics;
using namespace RDK2::SensorData;
using namespace RDK2::RMaps;

bool GmIncrementalScanMatcherModule::initConfigurationProperties()
{
	SESSION_TRY_START(session)
		Common::createDefaultProperties(session, true);
		
		// data queues
		session->createQueue(PROPERTY_OUT_DATA_QUEUE, "Queue for corrected data");
		session->createQueue(PROPERTY_IN_DATA_QUEUE, "Input queue with laser data");
		
		// estimated pose
		session->createPose(PROPERTY_ESTIMATED_POSE, "Estimated pose");
		
		// bypass scanmatchermodule
		session->createBool(PROPERTY_BYPASS_SCANMATCHER, "By-pass scanmatcher (copy odometry to estimated pose in laser data)", false);
		
		// initial pose
		/* :WARNING:10/12/2010 06:45:24 PM:LM: disabled since official gmapping doesn't have setInitialPose() */
#if 0
		session->createPose(PROPERTY_INITIAL_POSE, "Robot initial pose", Point2od(0., 0., 0.));
#endif
		// processor constructor properties
		session->createDouble(PROPERTY_PROCESSOR_MAP_SIZE_X, "Processor map size along x axis", RDouble::M, 200.);
		session->createDouble(PROPERTY_PROCESSOR_MAP_SIZE_Y, "Processor map size along y axis", RDouble::M, 200.);
		session->createDouble(PROPERTY_PROCESSOR_MAP_DELTA, "Processor map precision", RDouble::M, 0.05);
	
		// commands
		session->createBool(PROPERTY_CMD_RELOAD_PARAMETERS, "Reload some scanmatcher parameters", false);
			/* :WARNING:10/12/2010 06:45:24 PM:LM: disabled since official gmapping doesn't have resetPose() */
#if 0
		session->createBool(PROPERTY_CMD_RESET_POSE, "Reset to initial pose", false);
#endif
		session->createBool(PROPERTY_CMD_RESTART_ALL, "Restart all", false);

		// scan matcher parameters
		session->createDouble(PROPERTY_ANGULAR_UPDATE, "Angular update (minimum angular displacement between two update)", RDouble::RAD, deg2rad(0.));
		session->createDouble(PROPERTY_LINEAR_UPDATE, "Linear update (minimum linear displacement between two update)",RDouble::M, 0.);
		session->createInt(PROPERTY_LIKELIHOOD_SKIP, "Likelihood skip", 0);
		session->createBool(PROPERTY_GENERATE_MAP, "Generate map", true);
		session->createDouble(PROPERTY_ENLARGE_STEP, "Enlarge step", RDouble::OTHER, 10.);
		session->createDouble(PROPERTY_FREE_CELL_RATIO, "Free cell ratio", RDouble::M, 1.42);
		session->createInt(PROPERTY_INITIAL_BEAMS_SKIP, "Initial beams skip", 0);
		session->createDouble(PROPERTY_FULLNESS_THRESHOLD, "Fullness threshold", RDouble::OTHER, 0.1);
		session->createDouble(PROPERTY_LINEAR_ODOMETRY_RELIABILITY, "Linear odometry reliability", RDouble::REAL, 0.);
		session->createDouble(PROPERTY_ANGULAR_ODOMETRY_RELIABILITY, "Angular odometry reliability", RDouble::REAL, 0.);
		session->createDouble(PROPERTY_USABLE_RANGE, "Usable range", RDouble::M, 49.);
		session->createDouble(PROPERTY_LASER_MAX_RANGE, "Laser max range",RDouble::M, 49.);
		session->createDouble(PROPERTY_GAUSSIAN_SIGMA, "Gaussian sigma", RDouble::OTHER, 0.02);
		session->createInt(PROPERTY_KERNEL_SIZE, "Kernel size", 0);
		session->createDouble(PROPERTY_OPT_ANGULAR_DELTA, "Angular delta",RDouble::RAD, 0.05);
		session->createDouble(PROPERTY_OPT_LINEAR_DELTA, "Linear delta",RDouble::M, 0.05);
		session->createInt(PROPERTY_OPT_RECURSIVE_ITERATIONS, "Recursive iterations", 4);
		session->createDouble(PROPERTY_REG_SCORE, "Reg score", RDouble::OTHER, 1e4);
		session->createDouble(PROPERTY_CRIT_SCORE,"Crit score", RDouble::OTHER, 0.);
		
		// initial scanmatcher map
		session->createEmptyMap(PROPERTY_INITIAL_MAP, "Initial map");
		session->createBool(PROPERTY_USE_INITIAL_MAP, "Use initial map", false);
	SESSION_END(session)
	return true;
	SESSION_CATCH_TERMINATE(session)
	return false;
}

void GmIncrementalScanMatcherModule::createProcessor()
{
	if (processor) delete processor;
	if (session->getBool(PROPERTY_USE_INITIAL_MAP)) {
		// FIXME please implement this!
		/*ScanMatcherMap smmap(GMapping::Point(0.,0.), 
			session->getDouble(PROPERTY_PROCESSOR_MAP_SIZE_X) * -0.5,
			session->getDouble(PROPERTY_PROCESSOR_MAP_SIZE_Y) * -0.5,
			session->getDouble(PROPERTY_PROCESSOR_MAP_SIZE_X) * 0.5,
			session->getDouble(PROPERTY_PROCESSOR_MAP_SIZE_Y) * 0.5,
			session->getDouble(PROPERTY_PROCESSOR_MAP_DELTA));
		session->lock(PROPERTY_INITIAL_MAP, HERE);
		RMapImage* rmi = session->getObjectAsL<RMapImage>(PROPERTY_INITIAL_MAP);
		
		session->unlock(PROPERTY_INITIAL_MAP);
		processor = new GMapping::ScanMatcherProcessor(smmap);*/
	}
	else {
		processor = new GMapping::ScanMatcherProcessor(
			session->getDouble(PROPERTY_PROCESSOR_MAP_SIZE_X) * -0.5,
			session->getDouble(PROPERTY_PROCESSOR_MAP_SIZE_Y) * -0.5,
			session->getDouble(PROPERTY_PROCESSOR_MAP_SIZE_X) * 0.5,
			session->getDouble(PROPERTY_PROCESSOR_MAP_SIZE_Y) * 0.5,
			1.,
			session->getDouble(PROPERTY_PROCESSOR_MAP_DELTA));
	}
}

bool GmIncrementalScanMatcherModule::init()
{
	SESSION_TRY_START(session)
		createProcessor();
		flushParameters();
		setInitialPose();
		
		session->queueSubscribe(PROPERTY_IN_DATA_QUEUE);
		session->listen(PROPERTY_IN_DATA_QUEUE);
	SESSION_END(session)
	return true;
	SESSION_CATCH_TERMINATE(session)
	return false;
}

void GmIncrementalScanMatcherModule::exec()
{
	bool sensorMapComputed = false;
	double linearDistance = 0., angularDistance = 0.;
	GMapping::OrientedPoint oldOdoPose, oldMatchedPose;

	while (session->wait(), !exiting) {
		SESSION_TRY_START(session)
			if (session->getBool(PROPERTY_CMD_RESTART_ALL)) {
				RDK_DEBUG_PRINTF("I'm doing global restart");
				createProcessor();
				flushParameters();
				setInitialPose();
				
				sensorMapComputed = false;
				linearDistance = 0.;	// FIXME
				angularDistance = 0.; 	// FIXME
				session->setBool(PROPERTY_CMD_RESTART_ALL, false);
			}
			
			if (session->getBool(PROPERTY_CMD_RELOAD_PARAMETERS)) {
				flushParameters();
				session->setBool(PROPERTY_CMD_RELOAD_PARAMETERS, false);
			}

			/* :WARNING:10/12/2010 06:45:24 PM:LM: disabled since official gmapping doesn't have resetPose() */
#if 0
			if (session->getBool(PROPERTY_CMD_RESET_POSE)) {
				Point2od pose = session->getPose(PROPERTY_INITIAL_POSE);
				GMapping::OrientedPoint newOdo(pose.x,pose.y,pose.theta);
				GMapping::OrientedPoint newPose(pose.x,pose.y,pose.theta);
				processor->resetPose(newOdo, newPose);
				oldOdoPose = newOdo;
				oldMatchedPose = newPose;
				session->setBool(PROPERTY_CMD_RESET_POSE, false);
			}
#endif			
			std::vector<const RLaserData *> vLaserData = session->queueFreezeAs<RLaserData>(PROPERTY_IN_DATA_QUEUE);
			
			// FIXME module disabled, loosing data
			if (!session->getBool(PROPERTY_MODULE_ENABLED)) {
				linearDistance = 0; angularDistance = 0;
				SESSION_CONTINUE(session);
			}
			
			for (std::vector<const RLaserData *>::iterator it = vLaserData.begin(); it != vLaserData.end(); it++) {
			
				if (session->getBool(PROPERTY_BYPASS_SCANMATCHER)) {
					Point2od poseDiff = (*it)->odometryPose.toLocalReferenceSystem(Point2od(oldOdoPose.x, oldOdoPose.y, oldOdoPose.theta));
					Point2od newEstimatedPose = poseDiff.toGlobalReferenceSystem(
						Point2od(oldMatchedPose.x, oldMatchedPose.y, oldMatchedPose.theta));
					ROdometryData* rod = (ROdometryData*) (*it)->clone();
					rod->estimatedPose = newEstimatedPose;
					rod->odometryPose = newEstimatedPose;
					session->setPose(PROPERTY_ESTIMATED_POSE, newEstimatedPose);
					session->queuePush(PROPERTY_OUT_DATA_QUEUE, rod);
					GMapping::OrientedPoint gop(newEstimatedPose.x, newEstimatedPose.y, newEstimatedPose.theta);
					GMapping::OrientedPoint gopOdo((*it)->odometryPose.x, (*it)->odometryPose.y, (*it)->odometryPose.theta);
					/* :WARNING:10/12/2010 06:45:24 PM:LM: disabled since official gmapping doesn't have resetPose() */
#if 0
					processor->resetPose(gopOdo, gop);
#endif
					processor->matcher().invalidateActiveArea();
					continue;
				}
						
				if (!sensorMapComputed) {
					computeSensorMap(*it);
					processor->setSensorMap(sensorMap, std::string((*it)->ipc_hostname));
					processor->init();
					oldMatchedPose = processor->getPose();
					oldOdoPose.x = (*it)->odometryPose.x;
					oldOdoPose.y = (*it)->odometryPose.y;
					oldOdoPose.theta = (*it)->odometryPose.theta;
					linearDistance = 1000.0;	// force update
					angularDistance = 1000.0;	// force update
					RDK_INFO_PRINTF("Configuration constructed from 1st scan %.2f %.2f %.2f", 
						oldOdoPose.x, oldOdoPose.y, oldOdoPose.theta);
					sensorMapComputed = true;
				}
				
				GMapping::SensorMap::const_iterator s = sensorMap.find((*it)->ipc_hostname);
				if (s == sensorMap.end()) {
					RDK_ERROR_STREAM("Sensor " << (*it)->ipc_hostname << " not in sensorMap");
					SESSION_CONTINUE(session);
				} 
				
				double lx = (*it)->odometryPose.x, ly = (*it)->odometryPose.y, lth = (*it)->odometryPose.theta;

				const GMapping::RangeSensor* rs = dynamic_cast<const GMapping::RangeSensor*>(s->second);
				if (!rs) rs = static_cast<const GMapping::RangeSensor*>(s->second);
				GMapping::RangeReading rr(rs,(*it)->timestamp);
				rr.resize(rs->beams().size());
				for (unsigned int i = 0; i < rs->beams().size(); i++) rr[i] = (*it)->points[i].reading;
					
				rr.setPose(GMapping::OrientedPoint(lx,ly,lth));
					
				GMapping::OrientedPoint dmove(lx-oldOdoPose.x, ly-oldOdoPose.y, lth-oldOdoPose.theta);
				linearDistance += sqrt(dmove.x * dmove.x + dmove.y * dmove.y);
				angularDistance += fabs(atan2(sin(dmove.theta), cos(dmove.theta)));

				GMapping::OrientedPoint move = GMapping::absoluteDifference(rr.getPose(), oldOdoPose);
				GMapping::OrientedPoint op = GMapping::absoluteSum(oldMatchedPose, move);

				// the robot has walked enough: process the scan
				bool processed = false;
				if (linearDistance >= session->getDouble(PROPERTY_LINEAR_UPDATE)
				|| angularDistance >= session->getDouble(PROPERTY_ANGULAR_UPDATE))  {
					linearDistance = 0.;
					angularDistance = 0.;
					processor->processScan(rr);
					op = processor->getPose();
					processed = true;
				}

				if (processed) {
					session->setPose(PROPERTY_ESTIMATED_POSE, Point2od(op.x, op.y, op.theta));
					RLaserData* cld = dynamic_cast<RLaserData *>((*it)->clone());
					cld->estimatedPose.x = op.x;
					cld->estimatedPose.y = op.y;
					cld->estimatedPose.theta = op.theta;
					session->queuePush(PROPERTY_OUT_DATA_QUEUE, cld);
				}					
					
				oldOdoPose = GMapping::OrientedPoint(lx,ly,lth);
				oldMatchedPose = op;
			}
		SESSION_END_CATCH_TERMINATE(session)
	}
}

void GmIncrementalScanMatcherModule::flushParameters(bool bypassScanMatcher)
{
	processor->matcher().setlikelihoodSkip(session->getInt(PROPERTY_LIKELIHOOD_SKIP));
	processor->matcher().setgenerateMap(session->getBool(PROPERTY_GENERATE_MAP));
	processor->matcher().setenlargeStep(session->getDouble(PROPERTY_ENLARGE_STEP));
	processor->matcher().setfreeCellRatio(session->getDouble(PROPERTY_FREE_CELL_RATIO));
	processor->matcher().setinitialBeamsSkip(session->getInt(PROPERTY_INITIAL_BEAMS_SKIP));
	processor->matcher().setfullnessThreshold(session->getDouble(PROPERTY_FULLNESS_THRESHOLD));
	processor->matcher().setlinearOdometryReliability(session->getDouble(PROPERTY_LINEAR_ODOMETRY_RELIABILITY));
	processor->matcher().setangularOdometryReliability(session->getDouble(PROPERTY_ANGULAR_ODOMETRY_RELIABILITY));

	processor->setMatchingParameters(
		session->getDouble(PROPERTY_USABLE_RANGE), 
		session->getDouble(PROPERTY_LASER_MAX_RANGE), 
		session->getDouble(PROPERTY_GAUSSIAN_SIGMA), 
		session->getInt(PROPERTY_KERNEL_SIZE), 
		session->getDouble(PROPERTY_OPT_LINEAR_DELTA),
		session->getDouble(PROPERTY_OPT_ANGULAR_DELTA), 
		session->getInt(PROPERTY_OPT_RECURSIVE_ITERATIONS),
		false);
	
	processor->setRegistrationParameters(
		session->getDouble(PROPERTY_REG_SCORE), 
		session->getDouble(PROPERTY_CRIT_SCORE));
}

/* :WARNING:10/12/2010 06:45:24 PM:LM: disabled since official gmapping doesn't have resetPose() */
#if 0
void GmIncrementalScanMatcherModule::setInitialPose()
{
	Point2od pose = session->getPose(PROPERTY_INITIAL_POSE);
	processor->setInitialPose(GMapping::OrientedPoint(pose.x,pose.y,pose.theta));
}
#endif

void GmIncrementalScanMatcherModule::computeSensorMap(const RLaserData* rld)
{
	GMapping::RangeSensor* sensor =
		new GMapping::RangeSensor(
			std::string(rld->ipc_hostname),
			(unsigned int) rld->points.size(), 0.,
			GMapping::OrientedPoint(rld->laserPose.x,rld->laserPose.y,rld->laserPose.theta),
			session->getDouble(PROPERTY_LASER_MAX_RANGE));
	
	RDK_INFO_STREAM("SensorMap: name=" << rld->ipc_hostname << " "
			<< "laserPose: " << rld->laserPose.x << " " << rld->laserPose.y << " " << rld->laserPose.theta << " "
			<< "laser max range " << rld->maxReading);
	
	std::ostringstream os;
	os << "Found " << rld->points.size() << " Beams :";
	for (unsigned int i=0; i<rld->points.size(); i++){
		(sensor->beams())[i].span=0.;
		(sensor->beams())[i].pose=GMapping::OrientedPoint(0,0,rld->points[i].theta);
		os << rld->points[i].theta << " ";
	}
	os << " Beams were " << rld->points.size();

	processor->matcher().setlaserMaxRange(session->getDouble(PROPERTY_LASER_MAX_RANGE));
	processor->matcher().setusableRange(session->getDouble(PROPERTY_USABLE_RANGE));
	
	sensorMap.insert(make_pair(sensor->getName(), sensor));
	RDK_INFO_STREAM("Sensor add to sensorMap: name = " << sensor->getName());
	//RDK_INFO_STREAM(os.str());
}

void GmIncrementalScanMatcherModule::cleanup() { }

MODULE_FACTORY(GmIncrementalScanMatcherModule);

}} // namespace
