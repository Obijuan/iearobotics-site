#ifndef RDK_MODULE_TARGETMODULE
#define RDK_MODULE_TARGETMODULE

#include <rdkcore/modules/module.h>

namespace RDK2 { namespace RAgent {

#define EVENT_HANDLER_CLASS TargetModule

class TargetModule : public Module {
public:
	TargetModule() { }
	virtual ~TargetModule() { }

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
