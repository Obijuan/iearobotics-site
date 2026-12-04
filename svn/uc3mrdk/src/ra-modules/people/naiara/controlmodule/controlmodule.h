#ifndef RDK_MODULE_CONTROLMODULE
#define RDK_MODULE_CONTROLMODULE

#include <rdkcore/modules/module.h>

namespace RDK2 { namespace RAgent {

#define EVENT_HANDLER_CLASS ControlModule

class ControlModule : public Module {
public:
	ControlModule() { }
	virtual ~ControlModule() { }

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
