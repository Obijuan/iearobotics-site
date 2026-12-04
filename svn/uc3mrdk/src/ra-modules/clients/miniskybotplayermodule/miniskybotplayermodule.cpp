/*
 *    OpenRDK : OpenSource Robot Development Kit
 *    Copyright (C) 2007, 2008  Daniele Calisi, Andrea Censi (<first_name>.<last_name>@dis.uniroma1.it)
 *
 *    This program is free software: you can redistribute it and/or modify
 *    it under the terms of the GNU General Public License as published by
 *    the Free Software Foundation, either version 3 of the License, or
 *    (at your option) any later version.
 *
 *    This program is distributed in the hope that it will be useful,
 *    but WITHOUT ANY WARRANTY; without even the implied warranty of
 *    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 *    GNU General Public License for more details.
 *
 *    You should have received a copy of the GNU General Public License
 *    along with this program.  If not, see <http://www.gnu.org/licenses/>.
 *
 */

#define MODULE_NAME "MiniSkyBotPlayerModule"

#include <rdkcore/geometry/utils.h>
#include <rdkcore/geometry/robotmodels.h>
#include <rdkcore/robot/robotmodule.h>
#include <rdkcore/rsensordata/rodometrydata.h>
#include <rdkcore/rsensordata/rblobdata.h>
#include <rdkcore/rsensordata/rfiducialdata.h>
#include <rdkcore/sensordata/laserdata.h>
#include <rdkcore/logging/logging.h>
#define LOGGING_MODULE MODULE_NAME

#include "miniskybotplayermodule.h"
#include <cstring>

#include "miniskybotplayermodule_names.h"

namespace RDK2 { namespace RAgent {

bool MiniSkyBotPlayerModule::initConfigurationProperties()
{
	SESSION_TRY_START(session)

		Common::createDefaultProperties(session, true);
		Common::createRobotProperties(session);
		session->createString(PROPERTY_PLAYERSERVER_HOST, "Player server host", "localhost", READ_ONLY);
		session->createInt(PROPERTY_PLAYERSERVER_PORT, "Player server port", PLAYER_PORTNUM, READ_ONLY);
		session->createString(PROPERTY_SIMSERVER_HOST, "Simulation server (Player) host", "localhost", READ_ONLY);
		session->createInt(PROPERTY_SIMSERVER_PORT, "Simulation server (Player) port", PLAYER_PORTNUM, READ_ONLY);
		session->createBool(PROPERTY_ENABLE_IR_SHORT, "Enable ir ranger (short) client", true);
		session->createBool(PROPERTY_ENABLE_IR_LONG, "Enable ir ranger (long) client", true);
		session->createBool(PROPERTY_ENABLE_SONAR, "Enable sonar ranger client", true);
                //New for motors
                session->createBool(PROPERTY_ENABLE_MOTORS, "Enable motors client", true);
		session->createBool(PROPERTY_ENABLE_GROUND_TRUTH, "Enable ground truth pose", false);
		session->createPose(PROPERTY_GROUND_TRUTH_POSE, "Ground truth pose", Point2od(0., 0., 0.));


		session->createDouble(PROPERTY_SLEEP, "Time to wait between read()s. ", RDouble::SEC, 0.010);

		session->createBool(PROPERTY_CMD_SIMULATION_SET_POSE, "Reset robot pose in simulation", false);
		session->createPose(PROPERTY_CMD_SIMULATION_SET_POSE_ARG, "Pose to reset in simulation", Point2od(0., 0., 0.));
		session->createPose(PROPERTY_WORLD_CENTER, "Center of the simulated world", Point2od(0., 0., 0.));

		session->createString(PROPERTY_ROBOT_NAME, "Robot name used within Player/Stage world", "MiniSkyBot");

		session->createStorage("RSonarData", PROPERTY_MS_SONAR_DATA, "Sonar Data");
		session->createStorage("RSonarData", PROPERTY_IR_SHORT_DATA, "IR Short Data");
		session->createStorage("RSonarData", PROPERTY_IR_LONG_DATA, "IR Long Data");
                SESSION_END(session)
	return true;
	SESSION_CATCH_TERMINATE(session)
	return false;
}

bool MiniSkyBotPlayerModule::init()
{
	SESSION_TRY_START(session)

		string host = session->getString(PROPERTY_PLAYERSERVER_HOST);
		int port = session->getInt(PROPERTY_PLAYERSERVER_PORT);
		RDK_DEBUG_STREAM("Connecting to Player server at " << host << ":" << port);

		try {

			playerClient = new PlayerClient(host, port);
			if (!playerClient) {
				RDK_ERROR_PRINTF("Cannot connect to Player server at %s:%d", host.c_str(), port);
				return false;
			}

			playerClient->SetDataMode(PLAYER_DATAMODE_PULL);
			playerClient->SetReplaceRule(true, -1, -1, -1);

			RDK_TRACE_STREAM("Available devices:");
			playerClient->RequestDeviceList();
			list<playerc_device_info_t> devs = playerClient->GetDeviceList();
			for (list<playerc_device_info_t>::iterator it = devs.begin();
			it != devs.end(); ++it) {
				RDK_TRACE_PRINTF("Driver '%s', interface: %s, index %d",
								it->drivername, playerClient->LookupName(it->addr.interf).c_str(), it->addr.index);
			}

			
			if (session->getBool(PROPERTY_ENABLE_GROUND_TRUTH)) {
				simClient = new PlayerClient(
													session->getString(PROPERTY_SIMSERVER_HOST)
													,
													session->getInt(PROPERTY_SIMSERVER_PORT));
				if (!simClient) {
					RDK_ERROR_PRINTF("Cannot connect to Simulation server at %s:%d", host.c_str(), port);
					return false;
				}
				simulationProxy = new SimulationProxy(simClient, 0);
				RDK_DEBUG_PRINTF("Simulation proxy enabled");
			}

			//New for motors
			if (session->getBool(PROPERTY_ENABLE_MOTORS)) {
				 positionProxy = new Position2dProxy(playerClient, 0);
				 positionProxy->SetMotorEnable(true);
				 RDK_DEBUG_PRINTF("Motors enabled");
			}

			if (session->getBool(PROPERTY_ENABLE_SONAR)) {
				sonarProxy = new SonarProxy(playerClient, 0);
				sonarProxy->RequestGeom();
				RDK_DEBUG_PRINTF("Sonar enabled");
			}

			if (session->getBool(PROPERTY_ENABLE_IR_LONG)) {
				ir_longProxy = new SonarProxy(playerClient, 1);
				ir_longProxy->RequestGeom();
				RDK_DEBUG_PRINTF("IR Long enabled");
			}

			if (session->getBool(PROPERTY_ENABLE_IR_SHORT)) {
				ir_shortProxy = new SonarProxy(playerClient, 2);
				ir_shortProxy->RequestGeom();
				RDK_DEBUG_PRINTF("IR Short enabled");
			}
			RDK_INFO_STREAM("Connected to player server at " << host << ":" << port);
		}
		catch (PlayerCc::PlayerError e) {
			ostringstream oss;
			oss << e;
			RDK_ERROR_PRINTF("Cannot connect to player server: %s", oss.str().c_str());
			return false;
//			return true;
		}
	SESSION_END_CATCH_TERMINATE(session)
	return true;
}

void MiniSkyBotPlayerModule::exec()
{
	 while (session->dontWait(), !exiting) {
		  try {
				playerClient->Read();
		  }
		  catch (const PlayerCc::PlayerError&) {
				RDK_ERROR_PRINTF("Error in reading from server, retrying in 1s...");
				sleep(1);
				continue;
		  }
		  double sleepTime = 0.0;

		SESSION_TRY_START(session)
		if (session->getBool(PROPERTY_ENABLE_MOTORS))       readOdometry();
		if (session->getBool(PROPERTY_ENABLE_SONAR))        readSonar();
		if (session->getBool(PROPERTY_ENABLE_IR_LONG))        readIRLong();
		if (session->getBool(PROPERTY_ENABLE_IR_LONG))        readIRShort();

		//New for motors

		if (session->getBool(PROPERTY_ENABLE_GROUND_TRUTH)) readGroundTruthPose();
		//New for motors
		if (session->getBool(PROPERTY_ENABLE_MOTORS)) updatePlayerSpeed(session);


			if (session->getBool(PROPERTY_CMD_SIMULATION_SET_POSE)) {
				session->setBool(PROPERTY_CMD_SIMULATION_SET_POSE, false);
				if (simulationProxy) {
					Point2od poseToSet = session->getPose(PROPERTY_CMD_SIMULATION_SET_POSE_ARG);
					char * cstr;
					string name = session->getString(PROPERTY_ROBOT_NAME);
					cstr = new char [name.size()+1];
					strcpy (cstr, name.c_str());
					poseToSet = add(session->getPose(PROPERTY_WORLD_CENTER),poseToSet);
					RDK_WARNING_STREAM("SimPOse " << poseToSet);
					simulationProxy->SetPose2d(cstr, poseToSet.x, poseToSet.y, poseToSet.theta);
				}
				else {
					RDK_ERROR_PRINTF("No simulation proxy available for resetting pose");
				}
			}
			sleepTime = session->getDouble(PROPERTY_SLEEP);

		SESSION_END_CATCH_TERMINATE(session)

		usleep((uint) (sleepTime * 1000 * 1000));
	}
}

void MiniSkyBotPlayerModule::readGroundTruthPose() throw (SessionException)
{
	if (simulationProxy && !simulationProxy->IsValid()) return;	// NOTE: for some reason, IsValid will always be false for simulationProxy (ask Player mailing list)
	SESSION_TRY(session)
		Point2od pose;
		char * cstr;
		string name = session->getString(PROPERTY_ROBOT_NAME);
		cstr = new char [name.size()+1];
		strcpy (cstr, name.c_str());
		simulationProxy->GetPose2d(cstr, pose.x, pose.y, pose.theta);
		pose = difference(session->getPose(PROPERTY_WORLD_CENTER),pose);
		session->setPose(PROPERTY_GROUND_TRUTH_POSE, pose);
		delete [] cstr;
	SESSION_CATCH_RETHROW(session)
}

void MiniSkyBotPlayerModule::readOdometry() throw (SessionException)
{
	if (positionProxy && !positionProxy->IsValid()) return;

	ROdometryData * rod = new ROdometryData();

	rod->timestamp.setToNow();
	rod->ipc_timestamp.setToNow();

	Point2od pose;
	pose.x = positionProxy->GetXPos();
	pose.y = positionProxy->GetYPos();
	pose.theta = positionProxy->GetYaw();

	pose = difference(session->getPose(PROPERTY_WORLD_CENTER),pose);

	rod->odometryPose.x = pose.x;
	rod->odometryPose.y = pose.y;
	rod->odometryPose.theta = pose.theta;
	rod->estimatedPose = rod->odometryPose;
	rod->leftStalled = positionProxy->GetStall();
	rod->rightStalled = positionProxy->GetStall();
	rod->speed = positionProxy->GetXSpeed();
	rod->jog = positionProxy->GetYawSpeed();

	session->queuePush(PROPERTY_ROBOT_DATA_QUEUE, rod);
	session->setPose(PROPERTY_ROBOT_ODOMETRY_POSE, pose);
}

void MiniSkyBotPlayerModule::readSonar() throw(SessionException)
{
	if (sonarProxy && !sonarProxy->IsValid()) return;


	RSonarData* rsd = new RSonarData();
	

	rsd->minReading = 0; //sonarProxy->GetMinRange();
	rsd->maxReading = 8; //sonarProxy->GetMaxRange();
	rsd->sensorName = "sonar";
        int n = sonarProxy->GetCount();
        for (int i = 0; i < n; i++){
		SonarDevice sd;
		player_pose3d p_pose = sonarProxy->GetPose(i);
		sd.devicePose = Point2od(p_pose.px, p_pose.py, p_pose.pyaw);
		sd.reading = sonarProxy->GetScan(i);
		sd.counter = i;

		if (sd.reading <= rsd->minReading)
		{
			// rangerrangerProxy return 0 if the reading is not valid
			// (e.g. there is no obstacle => get maxReading)
			sd.reading = -1;
		}
		//lp.intensity  = rangerProxy->GetIntensity(i);
		sd.new_reading=true;
		rsd->devices.push_back(sd);
	}

	rsd->tag = "ROBOTSONAR";
	rsd->timestamp.setToNow();
	rsd->ipc_timestamp.setToNow();

	Point2od globalRobotPose;

	if (positionProxy != 0)
	{
		 globalRobotPose.x = positionProxy->GetXPos();
		 globalRobotPose.y = positionProxy->GetYPos();
		 globalRobotPose.theta = positionProxy->GetYaw();
	}

	rsd->odometryPose = globalRobotPose;
	rsd->estimatedPose = globalRobotPose;

	
	session->queuePush(PROPERTY_ROBOT_DATA_QUEUE, rsd->clone());
	session->setObject(PROPERTY_MS_SONAR_DATA, rsd->clone());
	session->setObject(PROPERTY_ROBOT_SONAR_DATA, rsd);
}

void MiniSkyBotPlayerModule::readIRShort() throw(SessionException)
{
	 if (!ir_shortProxy->IsValid()) return;

	 RSonarData* rsd = new RSonarData();
	 int n = ir_shortProxy->GetCount();

	 rsd->minReading = 0; //ir_shortProxy->GetMinRange();
	 rsd->maxReading = 0; //ir_shortProxy->GetMaxRange();
	 rsd->sensorName = "ir_short";

	 for (int i = 0; i < n; i++){
		 SonarDevice sd;
		 player_pose3d p_pose = ir_shortProxy->GetPose(i);
		 sd.devicePose = Point2od(p_pose.px, p_pose.py, p_pose.pyaw);
		 sd.reading = ir_shortProxy->GetScan(i);
		 sd.counter = i;

		 if (sd.reading <= rsd->minReading)
		 {
			 // rangerProxy return 0 if the reading is not valid
			 // (e.g. there is no obstacle => get maxReading)
			 sd.reading = -1;
		 }

		 sd.new_reading=true;
		 rsd->devices.push_back(sd);
	 }

	 rsd->tag = "ROBOTIRSHORT";
	 rsd->timestamp.setToNow();
	 rsd->ipc_timestamp.setToNow();
	 //player_pose3d_t lpose = ir_shortProxy->GetPose(i);
	 Point2od globalRobotPose;

	 if (positionProxy != 0)
	 {
		  globalRobotPose.x = positionProxy->GetXPos();
		  globalRobotPose.y = positionProxy->GetYPos();
		  globalRobotPose.theta = positionProxy->GetYaw();
	 }

	 rsd->odometryPose = globalRobotPose;
	 rsd->estimatedPose = globalRobotPose;

	 session->queuePush(PROPERTY_ROBOT_DATA_QUEUE, rsd->clone());
	 session->setObject(PROPERTY_IR_SHORT_DATA, rsd);
}

void MiniSkyBotPlayerModule::readIRLong() throw(SessionException)
{
	 {
		  if (ir_longProxy && !ir_longProxy->IsValid()) return;

		  RSonarData* rsd = new RSonarData();
		  int n = ir_longProxy->GetCount();

		  rsd->minReading = 0; //ir_longProxy->GetMinRange();
		  rsd->maxReading = 0; //ir_longProxy->GetMaxRange();
		  rsd->sensorName = "ir_long";

		  for (int i = 0; i < n; i++){
			  SonarDevice sd;
			  player_pose3d p_pose = ir_longProxy->GetPose(i);
			  sd.devicePose = Point2od(p_pose.px, p_pose.py, p_pose.pyaw);
			  sd.reading = ir_longProxy->GetScan(i);
			  sd.counter = i;

			  if (sd.reading <= rsd->minReading)
			  {
				  // rangerProxy return -1 if the reading is not valid
				  // (e.g. there is no obstacle => get maxReading)
				  sd.reading = -1;
			  }
			  sd.new_reading=true;
			  //lp.intensity  = rangerProxy->GetIntensity(i);
			  rsd->devices.push_back(sd);
		  }

		  rsd->tag = "ROBOTIRSHORT";
		  rsd->timestamp.setToNow();
		  rsd->ipc_timestamp.setToNow();
		  Point2od globalRobotPose;

		  if (positionProxy != 0)
		  {
				globalRobotPose.x = positionProxy->GetXPos();
				globalRobotPose.y = positionProxy->GetYPos();
				globalRobotPose.theta = positionProxy->GetYaw();
		  }

		  rsd->odometryPose = globalRobotPose;
		  rsd->estimatedPose = globalRobotPose;

		  session->queuePush(PROPERTY_ROBOT_DATA_QUEUE, rsd->clone());
		  session->setObject(PROPERTY_IR_LONG_DATA, rsd);
	 }
}


void MiniSkyBotPlayerModule::updatePlayerSpeed(Session* session) throw (SessionException)
{
	if (!positionProxy) return;

	double desiredSpeed = session->getDouble(PROPERTY_ROBOT_DESIRED_SPEED);
	double desiredJog = session->getDouble(PROPERTY_ROBOT_DESIRED_JOG);

	positionProxy->SetSpeed(desiredSpeed, desiredJog);

	double robotSpeed = positionProxy->GetXSpeed();
	double robotJog = positionProxy->GetYawSpeed();

	session->setDouble(PROPERTY_ROBOT_SPEED, robotSpeed);
	session->setDouble(PROPERTY_ROBOT_JOG, robotJog);
}

#define COMMAND_ROBOT_SET_SPEED "setSpeed"
#define COMMAND_ROBOT_SET_JOG "setJog"
#define COMMAND_ROBOT_SET_SPEED_AND_JOG "setSpeedAndJog"

bool MiniSkyBotPlayerModule::parseRobotCmd(cstr cmd, Session* session)
{
	bool r = false;

	float arg1, arg2;

	if (0<sscanf(cmd.c_str(), COMMAND_ROBOT_SET_SPEED " %g", &arg1)){
		session->setDouble(PROPERTY_ROBOT_DESIRED_SPEED, arg1);
		r = true;
	}

	if (0<sscanf(cmd.c_str(), COMMAND_ROBOT_SET_JOG " %g", &arg1)){
		session->setDouble(PROPERTY_ROBOT_DESIRED_JOG, arg1);
		r = true;
	}

	if (0<sscanf(cmd.c_str(), COMMAND_ROBOT_SET_SPEED_AND_JOG " %g %g", &arg1, &arg2)){
		session->setDouble(PROPERTY_ROBOT_DESIRED_SPEED, arg1);
		session->setDouble(PROPERTY_ROBOT_DESIRED_JOG, arg2);
		r = true;
	}

	return r;
}

void MiniSkyBotPlayerModule::asyncAgentCmd(cstr cmd)
{
	SESSION_TRY_START(asyncSession)
		if (parseRobotCmd(cmd, asyncSession)) updatePlayerSpeed(asyncSession);
	SESSION_END_CATCH_TERMINATE(asyncSession)
}

void MiniSkyBotPlayerModule::cleanup()
{
	delete simulationProxy;
	delete positionProxy;
	delete sonarProxy;
	delete ir_shortProxy;
	delete ir_longProxy;
	delete playerClient;
}

MODULE_FACTORY(MiniSkyBotPlayerModule);

}} // namespace
