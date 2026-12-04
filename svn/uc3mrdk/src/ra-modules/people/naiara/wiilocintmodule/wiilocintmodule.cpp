#define MODULE_NAME "WiiLocIntModule"

#include "wiilocintmodule.h"
#include "wiilocintmodule_names.h"

#include <rdkcore/robot/robotmodule.h>
#include <rdkcore/logging/logging.h>
#include <rdkcore/ns.h>
#include <rdkcore/geometry/point.h>  
#include <rdkcore/logging/logging.h> 
#include <bluetooth/bluetooth.h>  
#include <bluetooth/hci.h>	
#include <bluetooth/hci_lib.h>	
#include <stdlib.h>
#include <rdkcore/repository/session.h>

#define LOGGING_MODULE MODULE_NAME

// output
#define PROPERTY_OUT_IR_ESTIMATED_POSE "out/IrEstimatedPose"  


namespace RDK2 { namespace RAgent {

bool WiiLocIntModule::initConfigurationProperties()
{
	SESSION_TRY_START(session)

		Common::createDefaultProperties(session, true);
			
			session->createPose(PROPERTY_OUT_IR_ESTIMATED_POSE, "IR Estimated Pose", Point2od(0., 0., 0.));
			
	SESSION_END(session)
	return true;
	SESSION_CATCH_TERMINATE(session)
	return false;
}

bool WiiLocIntModule::init() {
	
	SESSION_TRY_START(session)

		//Try to establish the connection with the wiimote device
		if(!initConnection()){    
			return false;
	    }
	   session->listenToTimer(100);
	    
	SESSION_END(session)
	return true;
	SESSION_CATCH_TERMINATE(session)
	return false;
}

bool WiiLocIntModule::initConnection(){
	
	str2ba(NULL,&addr);		
    wiimote_device = cwiid_open(&addr, CWIID_FLAG_MESG_IFC);   	//CWIID_FLAG_MESG_IFC: Enable the message based interfaces. 
	
	if(wiimote_device == NULL){ 
		RDK_ERROR_PRINTF("Wiimote connection not established");
		return false;
	}
	else{
		RDK_INFO_PRINTF("Wiimote connection stablished");
		
        cwiid_enable(wiimote_device,CWIID_FLAG_MESG_IFC); 
        cwiid_command(wiimote_device, CWIID_CMD_RPT_MODE, CWIID_RPT_IR); 		// Infrarred source

        struct cwiid_state g_wii_state;
		cwiid_get_state(wiimote_device, &g_wii_state);
		RDK_DEBUG_PRINTF("Battery life:  %f",100.* g_wii_state.battery / CWIID_BATTERY_MAX);
	 
		if(cwiid_set_mesg_callback(wiimote_device, cwiid_callback )){  // 	    // Enable interruptions
			RDK_WARNING_PRINTF("Unable to set message callback");
		}
		return true;
	}
}

void WiiLocIntModule::exec() {
	
	while (session->wait(), !exiting) {
		SESSION_TRY_START(session)
			session->setPose(PROPERTY_OUT_IR_ESTIMATED_POSE,estimatedPose);
		SESSION_END_CATCH_TERMINATE(session)
	}
}
MODULE_FACTORY(WiiLocIntModule);


void cwiid_callback(cwiid_wiimote_t *wiimote, int mesg_count,union cwiid_mesg mesg[], struct timespec *timestamp){
	 for (int i=0; i < mesg_count; i++)
	 {
		  switch (mesg[i].type) {
		  case CWIID_MESG_IR:
			 for (int j = 0; j < CWIID_IR_SRC_COUNT; j++) {
				  if (mesg[i].ir_mesg.src[j].valid) {
						double read_x = mesg[i].ir_mesg.src[j].pos[CWIID_X];
						double read_y = mesg[i].ir_mesg.src[j].pos[CWIID_Y];
						// computePose(read_x,read_y);
						//x = 18.*(x-165)/(603-165); // QUITAR
						//y = 26.*(y-121)/(673-121); // QUITAR
						estimatedPose.x=read_x;		   // QUITAR
						estimatedPose.y=read_y;		   // QUITAR
				  }
			 }
			 break;
		  case CWIID_MESG_STATUS:
		  case CWIID_MESG_BTN:
		  case CWIID_MESG_ACC:
		  case CWIID_MESG_NUNCHUK:
		  case CWIID_MESG_CLASSIC:
				break;
		  case CWIID_MESG_ERROR:
				if (cwiid_close(wiimote)) {
					 RDK_ERROR_PRINTF("Error on wiimote disconnect");
					 exit(-1);
				}
				RDK_ERROR_PRINTF("wiid msg error");
				exit(0);
				break;
		  default:
				break;
		  }
	 }
}

}} // namespace
