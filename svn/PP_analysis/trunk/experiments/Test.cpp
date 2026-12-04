#include "Experiment.h"

int main(void)
{
  const dReal STEP            = 0.001;
  const dReal PERIOD          = 6;
  const bool REALTIME         = false;
  const bool SHOWGUI          = true;
  const dReal AMPLITUDE       = 85;
  const dReal PHASE_DIFF      = 110;
  const dReal PHASE0          = 0;
  const int SIMULATION_CYCLES = 10;
  const int REPETITIONS       = 5;
  const string REC_FILE       = "";
  const string ENV_FILE       = "models/Minicube-I-flat-2.env.xml";

  Experiment exp(ENV_FILE,SHOWGUI);

  exp.run(AMPLITUDE, PHASE_DIFF, PHASE0, PERIOD,
           STEP, SIMULATION_CYCLES, REPETITIONS,
           REC_FILE, REALTIME);

  return 0;
}




