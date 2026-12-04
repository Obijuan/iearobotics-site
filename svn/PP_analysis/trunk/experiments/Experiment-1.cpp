#include "Experiment.h"

int main(void)
{
  const dReal STEP            = 0.005;
  const dReal PERIOD          = 2;
  const bool REALTIME         = true;
  const bool SHOWGUI          = true;
  const dReal AMPLITUDE       = 50;
  const dReal PHASE_DIFF      = 120;
  const dReal PHASE0          = 0;
  const int SIMULATION_CYCLES = 1; //-- Experiments with 1, 5, 10, 50 and 100
  const int REPETITIONS       = 2;
  const string REC_FILE       = ""; //-- Optional: experiment1.m

  Experiment exp("models/Minicube-I-flat.env.xml",SHOWGUI);

  exp.run(AMPLITUDE, PHASE_DIFF, PHASE0, PERIOD,
           STEP, SIMULATION_CYCLES, REPETITIONS,
           REC_FILE, REALTIME);

  return 0;
}




