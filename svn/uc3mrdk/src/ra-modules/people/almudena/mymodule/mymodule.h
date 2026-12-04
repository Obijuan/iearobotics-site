#ifndef RDK_MODULE_MYMODULE
#define RDK_MODULE_MYMODULE

#include <rdkcore/modules/module.h>

namespace RDK2 { namespace RAgent {

#define EVENT_HANDLER_CLASS MyModule

class MyModule : public Module {
public:
	MyModule() { }
	virtual ~MyModule() { }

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
