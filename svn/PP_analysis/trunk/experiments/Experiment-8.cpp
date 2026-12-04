#include "Experiment.h"
#include <fstream>

int main(void)
{
  const dReal SIM_STEP        = 0.001;
  const dReal PERIOD          = 6;
  const bool REALTIME         = false;
  const bool SHOWGUI          = true;
  //const dReal AMPLITUDE       = 10;
  const dReal PHASE_DIFF      = 160;  //-- 140 160
  const dReal PHASE0          = 0;
  const int SIMULATION_CYCLES = 10;
  const int REPETITIONS       = 10;
  const string REC_FILE       = "";
  const string ENV_FILE       = "models/Minicube-I-flat-2.env.xml";

  const int A_INC = 2;
  const string OCTAVE_FILE = "experiment8_PD160.m";

  Experiment exp(ENV_FILE,SHOWGUI);

  vector<dReal> StepVec;
  vector<int> aVec;
  dReal step;

  aVec.push_back(0);
  StepVec.push_back(0);

  //-- Measure the positive phase differences!
  for (int a=2; a<=80; a+=A_INC) {
    step=exp.run(a, PHASE_DIFF, PHASE0, PERIOD,
                 SIM_STEP,  SIMULATION_CYCLES, REPETITIONS,
                 REC_FILE, REALTIME);
    StepVec.push_back(step);
    aVec.push_back(a);
  }

  //-- Generate1 1the octave file
  ofstream file;
  file.open(OCTAVE_FILE.data(), ofstream::out);

  //-- Step vector
  file << "step" << PHASE_DIFF <<"=[";
  for (size_t n=0; n<StepVec.size(); n++) {
    file << StepVec[n] << " ";
  }
  file << "];" << endl;

  //-- Phase difference vector
  file << "a=[";
  for (size_t n=0; n<StepVec.size(); n++) {
    file << aVec[n] << " ";
  }
  file << "];" << endl;

  file << "plot(a,step"<<PHASE_DIFF << ");" << endl;
  file.close();

  return 0;
}




