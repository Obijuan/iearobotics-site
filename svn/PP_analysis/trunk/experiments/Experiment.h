#include "TestBase.h"

class Experiment : public TestBase
{
  public:
    Experiment(string envfile,bool showgui=true) :
       TestBase(envfile,"sinoscontroller",showgui),
       _amplitude(0), _period(2), _phase_diff(0),
       _SimulationCycles(2), _Repetitions(1)
       {};

    dReal run(dReal amplitude, dReal pd, dReal phase0, dReal period,
              dReal step, int SimulationCycles, int Repetitions,
              string rec_file, bool realtime=true);

  protected:
    dReal _amplitude;
    dReal _period;
    dReal _phase_diff;
    dReal _phase0;
    dReal _SimStep;
    int  _SimulationCycles;
    int  _Repetitions;
    bool _Realtime;
    string _rec_file;

  private:
    void _InitRobot();
    void _SimulatePeriod(dReal time=1.0,bool Realtime=true);
    dReal _Evaluation();
};



