#ifndef RDK_MODULE_SETNUMBERMODULE
#define RDK_MODULE_SETNUMBERMODULE

#include <rdkcore/modules/module.h>

namespace RDK2 { namespace RAgent {

#define EVENT_HANDLER_CLASS SetNumberModule

class SetNumberModule : public Module {
public:
	SetNumberModule() { }
	virtual ~SetNumberModule() { }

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
