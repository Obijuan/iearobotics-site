#include <openrave-core.h>
#include <boost/thread/thread.hpp>
#include <boost/bind.hpp>

using namespace OpenRAVE;
using namespace std;


void SetViewer(EnvironmentBasePtr penv, const string& viewername)
{
    ViewerBasePtr viewer = RaveCreateViewer(penv,viewername);
    penv->AddViewer(viewer);
    viewer->main(true);
}

int main(int argc, char ** argv)
{
    // initialize openrave and create the environment
    RaveInitialize(true);
    EnvironmentBasePtr penv = RaveCreateEnvironment();

    // Launch the viewer on a different thread and load the environment from a file
    boost::thread thviewer(boost::bind(SetViewer,penv,"qtcoin")); // create the viewer
    penv->Load("tut-01.xml");


    thviewer.join(); // wait for the viewer thread to exit
    penv->Destroy(); // destroy
    return 0;
}
