#ifndef RDK_MODULE_WIILOCMODULE
#define RDK_MODULE_WIILOCMODULE

#include <rdkcore/modules/module.h>
#include <cwiid.h>
namespace RDK2 { namespace RAgent {

#define EVENT_HANDLER_CLASS WiiLocModule

class WiiLocModule : public Module {
public:
	WiiLocModule() { }
	virtual ~WiiLocModule() { }

	bool initConfigurationProperties();
	bool init();
	void exec();
	bool initConnection();         ////////////////////////////////////////////////////////
	
private:
        //cwiid_wiimote_t wiimote_device;         /////////////////////////////////////////////////////////
    cwiid_wiimote_t* wiimote_device;
	bdaddr_t addr;                  /////////////////////////////////////////////////////////
    //cwiid_mesg *mesg[];				////////////////////////////////////////
     cwiid_mesg *mesg;
};

}} // namespace

#endif
