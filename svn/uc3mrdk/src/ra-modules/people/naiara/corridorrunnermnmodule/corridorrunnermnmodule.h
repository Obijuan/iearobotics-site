#ifndef RDK_MODULE_CORRIDORRUNNERMNMODULE
#define RDK_MODULE_CORRIDORRUNNERMNMODULE

#include <rdkcore/modules/module.h>

namespace RDK2 { namespace RAgent {

#define EVENT_HANDLER_CLASS CorridorRunnerMNModule

class CorridorRunnerMNModule : public Module {
public:
	CorridorRunnerMNModule() { }
	virtual ~CorridorRunnerMNModule() { }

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
