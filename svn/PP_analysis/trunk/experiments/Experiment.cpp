#include "Experiment.h"

//-- Initialize the Robot Oscillator's parameters
void Experiment::_InitRobot()
{

  cout << "-----INIT Robot---" << endl;
  cout << "Amplitude  : " << _amplitude << endl;
  cout << "Phase diff : " << _phase_diff << endl;
  cout << "Phase Ini  : " << _phase0 << endl;
  cout << "Period     : " << _period << endl << endl;

  stringstream os,is;
  is << "setamplitude " << _amplitude << " " << _amplitude << " ";
  pcontroller->SendCommand(os,is);

  is << "setinitialphase "<< _phase0 <<" "<< _phase0 + _phase_diff<< " ";
  pcontroller->SendCommand(os,is);

  is << "setoffset 0 0 ";
  pcontroller->SendCommand(os,is);

  is << "setperiod " << _period << " ";
  pcontroller->SendCommand(os,is);

  is << "oscillation off ";
  pcontroller->SendCommand(os,is);
}

//-- Perform the simulation. Time: fraction of period (in seconds)
void Experiment::_SimulatePeriod(dReal time,bool Realtime)
{
  int ticks = round(time*_period/_SimStep);

  //cout << "ticks: " << ticks << endl;

  //-- The robot is set to its initial state!
  for (int n=0; n<ticks; n++) {
      penv->StepSimulation(_SimStep);
      if (Realtime) usleep(_SimStep*1000000);
  }
}


//-- Robot Evaluation function
//-- RETURN: The mean step in ms
//-- Calculation: The robot is simulated during _SimulationCycles cycles
//-- The total distance is obtained. It is divided into SimulationCycles to return
//-- the mean step
dReal Experiment::_Evaluation()
{
    stringstream os,is;

    Vector vini = probot->GetCenterOfMass();
    for (int n=0; n<_SimulationCycles; n++) {
      //-- Put the robot in oscillation mode
      is << "oscillation on ";
      pcontroller->SendCommand(os,is);

      //-- Simulate one period!
      _SimulatePeriod(1,_Realtime);

      //-- Wait for the servos to reach their final ref. positions
      is << "oscillation off ";
      pcontroller->SendCommand(os,is);
      _SimulatePeriod(1.0/5.0, _Realtime);
    }

    //-- Calculate the total distance travelled by the robot
    Vector vfin = probot->GetCenterOfMass();
    Vector dist = vfin - vini;

    //-- Return the step, in ms with only one decimal digit
    //dReal step = round(dist.y/_SimulationCycles*10000)/10;
    dReal step = dist.y/_SimulationCycles*1000;

    return step;
}

dReal Experiment::run(dReal amplitude, dReal pd, dReal phase0, dReal period,
                      dReal SimStep, int SimulationCycles, int Repetitions,
                     string rec_file, bool realtime)
{
  _amplitude = amplitude;
  _phase_diff = pd;
  _phase0 = phase0;
  _period = period;
  _SimStep = SimStep;
  _Realtime = realtime;
  _SimulationCycles = SimulationCycles;
  _Repetitions = Repetitions;
  _rec_file = rec_file;

  _InitRobot();

  //-- Wait for the robot to reach the initial state
  _SimulatePeriod(1,false);

  //-- Get the initial Robot rotientation and translation
  Transform t0=probot->GetTransform();

  cout << "---- Simulation parameters ----" << endl;
  cout << "Repetitions      : " << _Repetitions << endl;
  cout << "Simulation cycles: " << _SimulationCycles << endl;
  cout << "Simulation Step  : " << _SimStep << " sec" << endl;
  cout << "-------------------------------" << endl << endl;

  //-- Start recording the servo's angle
  if (_rec_file!="") {
    stringstream os,is;
    is << "record_on  " << _rec_file << " ";
    pcontroller->SendCommand(os,is);
  }

  //-- Evaluate the robot!
  dReal step;
  dReal MeanStep=0;
  for (int n=0; n<_Repetitions; n++) {
    step = _Evaluation();
    MeanStep+=step;
    cout << "n: " << n << ", Step: " << round(step*1000)/1000 << endl;

    probot->SetTransform(t0);
  }

  //-- Calculate the mean step
  MeanStep = round(MeanStep/_Repetitions * 1000)/1000;

  //-- Stop recording the servo's angle
  if (_rec_file!="") {
    stringstream os,is;
    is << "record_off ";
    pcontroller->SendCommand(os,is);
  }

  cout << "Mean Step: " << MeanStep << endl;
  cout << "FIN!" << endl;

  return MeanStep;
}


