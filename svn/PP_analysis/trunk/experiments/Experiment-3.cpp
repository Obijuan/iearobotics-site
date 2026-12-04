#include "Experiment.h"

int main(void)
{
  const dReal STEP            = 0.001;
  const dReal PERIOD          = 2;  //-- Tested: 2,4,6,8,10,20
  const bool REALTIME         = true;
  const bool SHOWGUI          = true;
  const dReal AMPLITUDE       = 50;
  const dReal PHASE_DIFF      = 120;
  const dReal PHASE0          = 0;
  const int SIMULATION_CYCLES = 1;
  const int REPETITIONS       = 1;
  const string REC_FILE       = "experiment3_plot1.m"; //-- File= experiment3_plotx.m
  const string ENV_FILE       = "models/Minicube-I-flat.env.xml";

  Experiment exp(ENV_FILE,SHOWGUI);

  exp.run(AMPLITUDE, PHASE_DIFF, PHASE0, PERIOD,
           STEP, SIMULATION_CYCLES, REPETITIONS,
           REC_FILE, REALTIME);

  return 0;
}




