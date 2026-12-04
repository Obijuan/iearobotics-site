#ifndef RDK_MODULE_LOCALIZATIONMODULE
#define RDK_MODULE_LOCALIZATIONMODULE

#include <rdkcore/modules/module.h>

namespace RDK2 { namespace RAgent {

#define EVENT_HANDLER_CLASS LocalizationModule

class LocalizationModule : public Module {
public:
	LocalizationModule() { }
	virtual ~LocalizationModule() { }

	bool initConfigurationProperties();
	bool init();
	void exec();
	
	// Point2od computeEstimatedPose (Point2od ip, Point2od ap);

};

}} // namespace

#endif
