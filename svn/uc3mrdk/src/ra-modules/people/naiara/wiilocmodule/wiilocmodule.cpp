#define MODULE_NAME "WiiLocModule"

#include "wiilocmodule.h"
#include "wiilocmodule_names.h"

#include <rdkcore/robot/robotmodule.h>
#include <rdkcore/logging/logging.h>
#include <rdkcore/ns.h>
#include <rdkcore/geometry/point.h>  /////////////////////////////////////////////////
#include <rdkcore/logging/logging.h> /////////////////////////////////////////////////
#include <bluetooth/bluetooth.h>     ///////////////////////////////////
#include <bluetooth/hci.h>			   ///////////////////////////////////
#include <bluetooth/hci_lib.h>		   ///////////////////////////////////
//#include "module.h"			         /////////////////////////////////7
#include <stdlib.h>

#define LOGGING_MODULE MODULE_NAME

// output
#define PROPERTY_OUT_ESTIMATED_POSE "out/estimatedPose"     /////////////////////////////////////////////////

using namespace RDK2::Geometry;      /////////////////////////////////////////////////

namespace RDK2 { namespace RAgent {

bool WiiLocModule::initConfigurationProperties()
{
	SESSION_TRY_START(session)

		Common::createDefaultProperties(session, true);
		// in the repository the properties' name: /yourModuleName/maxSpeed
		// output property
		session->createPose(PROPERTY_OUT_ESTIMATED_POSE, "Estimated Pose", Point2od(0., 0., 0.)); /////////////////////////

	SESSION_END(session)
	return true;
	SESSION_CATCH_TERMINATE(session)
	return false;
}

bool WiiLocModule::init()
{
	SESSION_TRY_START(session)
		//Try to establish the connection with the wiimote device
		session->listenToTimer(0.0001);
		if(!initConnection()){    
			return false;
	    }
		
	SESSION_END(session)
	return true;
	SESSION_CATCH_TERMINATE(session)
	return false;
}

bool WiiLocModule::initConnection(){
	
	//hci_get_route(&addr); ///// Funcion que obtiene una MAC de un dispositivo cualquiera  // NO FUNCIONA BIEN
	str2ba(NULL,&addr); ///// Pasa como MAC un NULL											// FUNCIONA BIEN
	//str2ba("E0:E7:51:38:D5:F3",&addr); // Le pasa la MAC del mando						// FUNCIONA BIEN
	
	char str[40];			// Muestra la MAC
	ba2str(&addr,str);
	RDK_INFO_PRINTF("DEVICE'S ADDRESS %s",str);
    
    wiimote_device = cwiid_open(&addr, CWIID_FLAG_MESG_IFC);   ///////////////////// 
	//cwiid_wiimote_t *cwiid_open(bdaddr_t *bdaddr, int flags);
	//CWIID_FLAG_MESG_IFC: Enable the message based interfaces. 
	// CWIID_FLAG_CONTINOUS: Habilita los reportes continuos del Wiimote

	
	if(wiimote_device == NULL){ 
		RDK_INFO_PRINTF("Wiimote connection not established");
		return false;
	}
	else{
		RDK_ERROR_PRINTF("Wiimote connection stablished");
        cwiid_enable(wiimote_device,CWIID_FLAG_MESG_IFC);  // TAMBIEN SE PUEDE RECIBIR DE FORMA CONTINUA. CUAL ELEGIR?
        cwiid_command(wiimote_device, CWIID_CMD_RPT_MODE, CWIID_RPT_IR); // Captura de fuentes infrarrojas
		//cwiid_state g_wii_state;
		//cwiid_mesg_callback_t cwiid_callback;
        //cwiid_get_state(wiimote_device, &g_wii_state);
		//double d = ((100.* g_wii_state.battery) / CWIID_BATTERY_MAX);
		//RDK_INFO_PRINTF("Battery life: %d", d);
		
		return true;
	}
}

void WiiLocModule::exec()
{
	while (session->wait(), !exiting) {
		SESSION_TRY_START(session)

    int mesg_count=256;
	struct timespec timestamp;
	TimerR timer;
	timer.start();
	mesg = new cwiid_mesg[mesg_count];			// ??!!! 

     cwiid_get_mesg(wiimote_device, &mesg_count,&mesg,&timestamp); //----
     RDK_DEBUG_PRINTF("Time get_msg: %f", timer.getMs());
	 //cwiid_get_mesg(wiimote_device, int *mesg_count,union cwiid_mesg *mesg[], struct timespec *timestamp);
							RDK_INFO_PRINTF("Num Mensajes: %i", mesg_count);
	timer.start();
	for (int i=0; i < mesg_count; i++) {

 int numero = rand() % 11; 
if (numero < 2){

		  switch ((mesg+i)->type) {
		  case CWIID_MESG_IR: // Correct IR value
		  	 				RDK_INFO_PRINTF("Mensaje IR");
			 for (int j = 0; j < 1; j++) {  //  SOLO UN LED !! Normalemnte:(j < CWIID_IR_SRC_COUNT) = 4 -> por los 4 leds
				 		  	 				RDK_INFO_PRINTF("FOR");
				  if ((mesg+i)->ir_mesg.src[j].valid) {
					  		  	 				RDK_INFO_PRINTF("MENSAJE VALIDO");
						double x = (mesg+i)->ir_mesg.src[j].pos[CWIID_X];
						double y = (mesg+i)->ir_mesg.src[j].pos[CWIID_Y];
						session->setPose(PROPERTY_OUT_ESTIMATED_POSE, Point2od(x, y, 0.));
								  	 				RDK_INFO_PRINTF("Posición x: %f, y: %f",x,y);
						// Esperamos 0.1 segundos antes de volver a leer
						//session->listenToTimer(100.);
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
                                if (cwiid_close(wiimote_device)) {   // -----
					 RDK_ERROR_PRINTF("Error on wiimote disconnect");
					 exitRequested(); 	 //exit(-1);

				}
				RDK_ERROR_PRINTF("Recepcion Error");
				exitRequested();
				break;
		  default:
				break;
		  }
}
		RDK_DEBUG_PRINTF("Time for: %f", timer.getMs());
		delete[] mesg;
	 }	
		SESSION_END_CATCH_TERMINATE(session)
	}
}

MODULE_FACTORY(WiiLocModule);

}} // namespace
