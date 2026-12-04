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

/********************************************************************/
/* Setting the camera position and orientation                      */
/* Inputs: tx,ty,tz: camera position (translation)                  */
/*         axisx, axisy, axisz, ang: camera orientation (axis, ang) */
/********************************************************************/
void SetCamera(EnvironmentBasePtr penv,
               dReal tx, dReal ty, dReal tz,
               dReal axisx, dReal axisy, dReal axisz, dReal ang)
{
    //-- For the rotations, openrave uses quaternions. The conversion
    //-- between a rotation given by a rotation axis + angle and the quaterion
    //-- is given by:
    dReal q0 = cos(ang/2);
    dReal q1 = axisx*sin(ang/2);
    dReal q2 = axisy*sin(ang/2);
    dReal q3 = axisz*sin(ang/2);
    RaveVector<float> rotation(q0,q1,q2,q3);

    //-- Obtain the translation vector (directly from tx,ty and tz)
    RaveVector<float> translation(tx,ty,tz);

    //-- Calculate the transformation given by the rotation and translation
    RaveTransform<float> T(rotation,translation);

    //-- Apply the transformation to the camera!!
    penv->GetViewer()->SetCamera(T);
}

int main(int argc, char ** argv)
{
    // initialize openrave and create the environment
    RaveInitialize(true);
    EnvironmentBasePtr penv = RaveCreateEnvironment();

    // Launch the viewer on a different thread and load the environment from a file
    boost::thread thviewer(boost::bind(SetViewer,penv,"qtcoin")); // create the viewer
    penv->Load("tut-02.xml");
    usleep(300000); // wait for the viewer to init

    //-- Seting the camera
    SetCamera(penv,
              0.083849, -0.112475, 0.084824,
              0.850466, 0.328440, 0.410895, 1.192937);

    //-- Reading the bodies in the environment

    vector<KinBodyPtr> bodies;
    penv->GetBodies(bodies);

    cout << "There are " << bodies.size() << " bodies" << endl;
    for (unsigned int i=0; i<bodies.size(); ++i)
      cout << "Body " << i << ": " << bodies[i]->GetName() << endl;


    thviewer.join(); // wait for the viewer thread to exit
    penv->Destroy(); // destroy
    return 0;
}



