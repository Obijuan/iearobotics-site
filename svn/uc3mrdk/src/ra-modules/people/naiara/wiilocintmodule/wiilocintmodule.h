#ifndef RDK_MODULE_WIILOCINTMODULE
#define RDK_MODULE_WIILOCINTMODULE

#include <rdkcore/modules/module.h>
#include <cwiid.h>

namespace RDK2 { namespace RAgent {

#define EVENT_HANDLER_CLASS WiiLocIntModule

cwiid_mesg_callback_t cwiid_callback;
Point2od estimatedPose;

class WiiLocIntModule : public Module {
public:
	WiiLocIntModule() { }
	virtual ~WiiLocIntModule() { }

	bool initConfigurationProperties();
	bool init();
	void exec();
	bool initConnection();
	// void computePose(double x,double y);
	
private:
    cwiid_wiimote_t* wiimote_device;
	bdaddr_t addr;                  
    cwiid_mesg_callback_t* mesg_callback;  
   

};

}} // namespace

#endif
