#ifndef RDK_MODULE_CONTROLLERMODULE
#define RDK_MODULE_CONTROLLERMODULE

#include <rdkcore/modules/module.h>

namespace RDK2 { namespace RAgent {

#define EVENT_HANDLER_CLASS ControllerModule

class ControllerModule : public Module {
public:
	ControllerModule() { }
	virtual ~ControllerModule() { }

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
