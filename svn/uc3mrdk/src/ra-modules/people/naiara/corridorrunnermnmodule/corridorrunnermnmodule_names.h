// it is better to declare some define to be used as property names, in order to avoid misspelling in strings,
// declare here those defines for all your properties and use these; for example:

// #define PROPERTY_MY_BEAUTIFUL_STRING "myBeautifulString"
// #define PROPERTY_MAX_SPEED "maxSpeed"
// ...

  // inputs
  #define PROPERTY_LASER_DATA "in/laserData"

  // outputs
  #define PROPERTY_DESIRED_SPEED "out/desiredSpeed"
  #define PROPERTY_DESIRED_JOG "out/desiredJog"

  // parameters
  #define PROPERTY_CONTROL_SPEED "param/controlSpeed"
  #define PROPERTY_REDUCE_SPEED "param/reduceSpeed"
  #define PROPERTY_ANGLE "param/angle"
  #define PROPERTY_PROPORTIONAL_ACTION "param/proportionalAction"
  #define PROPERTY_MIN_DISTANCE "param/minDistance"


bool initConfigurationProperties();
bool init();
void exec();
