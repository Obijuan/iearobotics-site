#include "Experiment.h"
#include <fstream>

int main(void)
{
  const dReal SIM_STEP        = 0.001;
  const dReal PERIOD          = 6;
  const bool REALTIME         = false;
  const bool SHOWGUI          = true;
  const dReal AMPLITUDE       = 50;
  //const dReal PHASE_DIFF      = 120;
  const dReal PHASE0          = 0;
  const int SIMULATION_CYCLES = 10;
  const int REPETITIONS       = 10;
  const string REC_FILE       = "";
  const string ENV_FILE       = "models/Minicube-I-flat-2.env.xml";

  const int PD_INC = 2;
  const string OCTAVE_FILE = "experiment6_plot1.m";

  Experiment exp(ENV_FILE,SHOWGUI);

  vector<dReal> StepVec;
  vector<int> pdVec;
  dReal step;

  //-- Measure the negative phase diferences!
  for (int pd=-180; pd<0; pd+=PD_INC) {
    step=exp.run(AMPLITUDE, dReal(pd), PHASE0 + 180, PERIOD,
                 SIM_STEP,  SIMULATION_CYCLES, REPETITIONS,
                 REC_FILE, REALTIME);
    StepVec.push_back(step);
    pdVec.push_back(pd);
  }

  //-- Measure the positive phase differences!
  for (int pd=0; pd<=180; pd+=PD_INC) {
    step=exp.run(AMPLITUDE, dReal(pd), PHASE0, PERIOD,
                 SIM_STEP,  SIMULATION_CYCLES, REPETITIONS,
                 REC_FILE, REALTIME);
    StepVec.push_back(step);
    pdVec.push_back(pd);
  }

  //-- Generate1 1the octave file
  ofstream file;
  file.open(OCTAVE_FILE.data(), ofstream::out);

  //-- Step vector
  file << "step=[";
  for (size_t n=0; n<StepVec.size(); n++) {
    file << StepVec[n] << " ";
  }
  file << "];" << endl;

  //-- Phase difference vector
  file << "pd=[";
  for (size_t n=0; n<StepVec.size(); n++) {
    file << pdVec[n] << " ";
  }
  file << "];" << endl;

  file << "plot(pd,step);" << endl;
  file.close();

  return 0;
}




