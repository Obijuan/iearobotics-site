#ifndef RDK2_MODULE_MAPFROMIMAGEFILEMODULE
#define RDK2_MODULE_MAPFROMIMAGEFILEMODULE

#include <rdkcore/modules/module.h>

namespace RDK2 { namespace RAgent {

class MapFromImageFileModule : public Module {
public:
	MapFromImageFileModule() { }
	virtual ~MapFromImageFileModule() { }

	bool initConfigurationProperties();
	bool init();
	void exec();

private:
	void loadImage() throw (SessionException);
};

}} // namespace

#endif
