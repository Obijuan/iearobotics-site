

#-- Robot parameters
r=30;    #-- Wheels diameter (mm)
l=85/2;  #-- Distance between the com and the wheel (mm)


gamma=10;

O=(l/r)*gamma;


disp(O);

O=40;

trajectory(50,O,90,0,8,true);

axis([0,300,-150,150]);


