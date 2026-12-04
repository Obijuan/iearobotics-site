#ifndef RDK_MODULE_ACELEROMETERLOCMODULE
#define RDK_MODULE_ACELEROMETERLOCMODULE

#include <rdkcore/modules/module.h>

namespace RDK2 { namespace RAgent {

#define EVENT_HANDLER_CLASS AcelerometerLocModule

class AcelerometerLocModule : public Module {
public:
	AcelerometerLocModule() { }
	virtual ~AcelerometerLocModule() { }

	bool initConfigurationProperties();
	// bool initInterfaceProperties();
	bool init();
	void exec();
	// void exitRequested();
	// void cleanup();
	// void asyncAgentCmd(cstr cmd);
};

}} // namespace

#endif
