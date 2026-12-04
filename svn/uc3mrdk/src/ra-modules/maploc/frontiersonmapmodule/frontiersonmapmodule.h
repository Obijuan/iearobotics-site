#ifndef RDK2_MODULE_FRONTIERSONMAPMODULE
#define RDK2_MODULE_FRONTIERSONMAPMODULE

#include <rdkcore/modules/module.h>

#include <rdkcore/rmaps/rmapimage.h>
#include <rdkcore/modules/module.h>
#include <rdkcore/rmaps/rpathanswer.h>
#include <rdkcore/rmaps/rfrontier.h>

namespace RDK2 { namespace RAgent {

using namespace RDK2::RMaps;

class FrontiersOnMapModule : public Module {
public:
	virtual ~FrontiersOnMapModule() { }

	bool initConfigurationProperties();
	bool init();
	void exec();
};

}} // namespace

#endif
