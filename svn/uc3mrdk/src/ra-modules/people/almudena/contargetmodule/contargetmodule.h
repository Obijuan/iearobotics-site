#ifndef RDK_MODULE_CONTARGETMODULE
#define RDK_MODULE_CONTARGETMODULE

#include <rdkcore/modules/module.h>

namespace RDK2 { namespace RAgent {

#define EVENT_HANDLER_CLASS ContargetModule

class ContargetModule : public Module {
public:
	ContargetModule() { }
	virtual ~ContargetModule() { }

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
