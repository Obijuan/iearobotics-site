#define MODULE_NAME "SetNumberModule"

#include "setnumbermodule.h"
#include "setnumbermodule_names.h"

#include <rdkcore/robot/robotmodule.h>
#include <rdkcore/logging/logging.h>
#include <rdkcore/ns.h>
#define LOGGING_MODULE MODULE_NAME

namespace RDK2 { namespace RAgent {

bool SetNumberModule::initConfigurationProperties()
{
	   SESSION_TRY_START(session)
      Common::createDefaultProperties(session, true);
      session->createDouble(PROPERTY_A, "A addend", RDouble::M, 0.0);   
      session->createDouble(PROPERTY_B, "B addend", RDouble::M, 0.0);
   SESSION_END(session)
      return true;
   SESSION_CATCH_TERMINATE(session)
      return false;
}

// bool SetNumberModule::initInterfaceProperties() { }

bool SetNumberModule::init()
{
	// in the init() function you should initialize everything your module needs (drivers initialization,
	// sockets, and so on); all modules wait for all init() before they start
	SESSION_TRY_START(session)
		// here you can declare the events you are waiting in the main exec() loop,
		// for example:
		session->listenToTimer(500.);
	SESSION_END(session)
	return true;
	SESSION_CATCH_TERMINATE(session)
	return false;
}

void SetNumberModule::exec()
{
	while (session->wait(), !exiting) {
      SESSION_TRY_START(session)
         double a = session->getDouble(PROPERTY_A);
         double b = session->getDouble(PROPERTY_B);
         //double result = a + b;
         session->setDouble(PROPERTY_A, a);
         session->setDouble(PROPERTY_B, b);
      SESSION_END_CATCH_TERMINATE(session)
   }
}

// implement this if you need to force the exec to go out of the loop
// if the thread may be waiting not for the session->wait() semaphore:
// on closing, the main thread will set the exiting variables, call this exitRequested()
// function and then signal the session semaphores
// void SetNumberModule::exitRequested() { }

// implement this if you need to clean up things after the exec has exited
// void SetNumberModule::cleanup() { }

// void SetNumberModule::asyncAgentCmd(cstr cmd)
// {
//	SESSION_TRY_START(asyncSession)
//	// here you can parse 'cmd'
//	SESSION_END_CATCH_TERMINATE(asyncSession)
// }

MODULE_FACTORY(SetNumberModule);

}} // namespace
