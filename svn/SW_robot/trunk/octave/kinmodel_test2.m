
#-- Robot parameters
r=30;    #-- Wheels radius (mm)
l=85/2;  #-- Distance between the com and the wheel (mm)

#-- Oscillator's parameters
A= 20   * pi/180;
O1= 70    * pi/180;
O2=-O1;
T= 30;
PD= 90  * pi/180;
PHI0= 0  * pi/180;

tics = T*5;

n=[0:tics-1];

S1 = sin(2*pi*n/T + PHI0);
S2 = sin(2*pi*n/T + PD + PHI0);

C1 = cos(2*pi*n/T + PHI0);
C2 = cos(2*pi*n/T + PD + PHI0);

#-- These equations are correct! Validated!!
teta = r/(2*l) * (A*S1 - A*S2 + O1-O2) + pi/2;  #-- correction + 0.06
dx = r*pi*A/T * (C1 + C2) .* cos(teta);
dy = r*pi*A/T * (C1 + C2) .* sin(teta);

#-- Integrate dx and dy to obtain the x and y position
x=zeros(1,tics);
y=zeros(1,tics);
for t=[2:tics]
  x(t) = x(t-1)+dx(t-1);
  y(t) = y(t-1)+dy(t-1);
endfor;


