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
    Vector rotation(q0,q1,q2,q3);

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

    // Launch the viewer on a different thread and load the environment from a file
    boost::thread thviewer(boost::bind(SetViewer,penv,"qtcoin")); // create the viewer
    penv->Load("tut-02.xml");
    usleep(300000); // wait for the viewer to init

    //-- Seting the camera
    SetCamera(penv,
              0.149136, -0.200051, 0.143863,
              0.850466, 0.328440, 0.410895, 1.192937);

    KinBodyPtr 	pobj = penv->GetKinBody ("test");
    cout << "Object: " << pobj->GetName() << endl;

    //-- Get the initial Robot rotientation and translation
    Transform t0=pobj->GetTransform();

    //-- Move the object when a key is pressed
    Vector translation = t0.trans;
    char key;
    do {

        cout << "Pos: " << pobj->GetTransform().trans << " ";
        cout << "Rot: " << pobj->GetTransform().rot << endl;

        //-- Set the position
        cout << "Press any key (q to quit, r to reset) " << endl;
        cin >> key;

        if (key=='r') {  //-- Reset the object to the initial position
            pobj->SetTransform(t0);
            translation = t0.trans;
        } else {
            //-- Increase the translation
            translation = translation + Vector(0.02, 0, 0);

            //-- Calculate the new transformation and apply it!
            Transform t1(t0.rot,translation);
            pobj->SetTransform(t1);
        }

    } while (key!='q');

    cout << "Close the viewer window to finish" << endl;

    thviewer.join(); // wait for the viewer thread to exit
    penv->Destroy(); // destroy
    return 0;
}


/*

   //-- Set the physical engine
    penv->SetPhysicsEngine(RaveCreatePhysicsEngine(penv,"ode"));
    penv->GetPhysicsEngine()->SetGravity(Vector(0,0,-9.8));

*/

