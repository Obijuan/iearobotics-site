#include <openrave-core.h>
#include <boost/thread/thread.hpp>
#include <boost/bind.hpp>
#include <cmath>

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
    //-- For the rotations, openrave uses quaternions. The conversion between
    //-- the Axis-Angle format and quaterios is done by this function:
    Vector rotation =  quatFromAxisAngle (Vector(axisx,axisy,axisz), ang);

    //-- Obtain the translation vector (directly from tx,ty and tz)
    Vector translation(tx,ty,tz);

    //-- Calculate the transformation given by the rotation and translation
    Transform T(rotation,translation);

    //-- Apply the transformation to the camera!!
    penv->GetViewer()->SetCamera(T);
}

int main(int argc, char ** argv)
{
    // initialize openrave and create the environment
    RaveInitialize(true);
    EnvironmentBasePtr penv = RaveCreateEnvironment();

    //-- Initially the simulation is stopped
    penv->StopSimulation();

    // Launch the viewer on a different thread and load the environment from a file
    boost::thread thviewer(boost::bind(SetViewer,penv,"qtcoin")); // create the viewer
    penv->Load("tut-04.xml");
    usleep(300000); // wait for the viewer to init

    //-- Seting the camera
    SetCamera(penv,
              0.149136, -0.200051, 0.143863,
              0.850466, 0.328440, 0.410895, 1.192937);

    //-- Set the physical engine on
    //-- Set the terrestial gravity
    penv->SetPhysicsEngine(RaveCreatePhysicsEngine(penv,"ode"));
    penv->GetPhysicsEngine()->SetGravity(Vector(0,0,-9.8));

    //-- Get the Cube
    KinBodyPtr 	pobj = penv->GetKinBody ("test");
    cout << "Object: " << pobj->GetName() << endl;

    //-- The Cube is put over the floor, at a certain height
    //-- And is rotated 40 degrees.
    Vector rot =  quatFromAxisAngle (Vector(0,1,0), -M_PI/4.5);
    Transform t0(rot, Vector(0,0, 0.1));
    char key;

    //-- Set the initial Robot rotientation and translation
    pobj->SetTransform(t0);

    cout << "Press any key to start the simulation!" << endl;
    cin >> key;

    penv->StartSimulation(0.001);

    do {
        //-- Set the initial Robot rotientation and translation
        pobj->SetTransform(t0);

        cout << "Simulating.... q=quit, any key to reset" << endl;
        cin >> key;
        //penv->StopSimulation();
    } while (key!='q');

    cout << "Close the viewer window to finish" << endl;

    thviewer.join(); // wait for the viewer thread to exit
    penv->Destroy(); // destroy
    return 0;
}


