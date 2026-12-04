#ifndef RDK_MODULE_CLIENTMODULE
#define RDK_MODULE_CLIENTMODULE

#include <rdkcore/modules/module.h>
#include <SerialStream.h>

using namespace LibSerial;

namespace RDK2 { namespace RAgent {

#define EVENT_HANDLER_CLASS ClientModule

class ClientModule : public Module {
public:
	ClientModule() { }
	virtual ~ClientModule() { }

	bool initConfigurationProperties();
	bool init();
	bool trajectoryRefresh(const Event* e);
	void exec();
	void clientCreator(string device);
	void openPort(string device);
	void closePort();
	void setServoSpeed(int speed);
	void setServoAngle(int ang);
	int getServoData(int num_servo);
	void sendData();
	void receiveData();
	
	DECLARE_EVENT_HANDLER(trajectoryRefresh);
	SerialStream port; ///////////////////////////////////////////////
	int servo[3];
	double axis[3];
};

}} // namespace

#endif
