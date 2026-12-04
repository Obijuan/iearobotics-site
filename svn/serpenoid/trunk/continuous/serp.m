
%----------------------------------------------------------------
%-- (c) Dr. Juan Gonzalez-Gomez. January-2009
%----------------------------------------------------------------
%-- Distributed under the GPL license
%------------------------------------------------------------------------------
%  FUNCTION: serp(alpha,k,l,phi)
%     Calculate the (x,y) coordinates of the serpenoid curve points
%
%  PARAMETERS:
%      -alpha: Winding angle. Range: [0-120] degrees
%      -k    : Number of undulations (k>=0)
%      -l    : Length of the serpenoid curve
%      -phi  : Phase (in degrees)
%
%  RETURNS:
%     x,y : Vector with the x,y coordinates of every serpenoid curve point
%
%  EXAMPLE OF USE:
%    > [x,y]=serp(60,1,1,0);
%    > plot(x,y); axis equal;
%------------------------------------------------------------------------------
function [x y]=serp(alfa,k,l,phi)


  %--- The number of samples per undulation. The more samples, the more
  %-- accuracy, but more time is required for the computations
  SAMPLES_UND = 32;

  %-- The serpenoid number of samples
  %-- It is calcutated multiplying SAMPLES_UND by the number of undulations (k)
  SAMPLES=SAMPLES_UND*k;


  %-- Calculate the points in the s-axis. The are SAMPLES points uniformely
  %-- distributed along the s-axis.
  s=zeros(1,SAMPLES);
  s=linspace(0,1,SAMPLES);

 

  %-- Calculate the cartesian coordinates (x,y) for the unitary serpenoid
  [x1 y1] = serp_xy(s,alfa,k,phi);

  %-- The x,y coordinates are scaled by the length l
  x=l*x1;
  y=l*y1;


%----------------------------------------------------------------------------
%--- IMPLEMENTATION
%----------------------------------------------------------------------------



%----------------------------------------------------------------------
%-- This function calculates the (x,y) coordinates of every point s
%-- belonging to the unitary-serpenoid curve
%-- The mathematical functions are:
%--
%--   x(i) = Integral from 0 to s of the function
%--          cos( alpha*cos(2*pi*k*s + phi);
%--
%--   y(i) = Integral from 0 to s of the function
%--          sin( alpha*cos(2*pi*k*s + phi);
%--
%--   For calculating the integral, the quad() octave function is used
%--   The two functions to integrate should only have one variable (s)
%--   For that reason the rest of the parameters (alpha, k and phi) are
%--   passed as global variables.
%----------------------------------------------------------------------
function [x,y] = serp_xy(s,alfa,k,phi)

  %-- Declare the global variables
  global serp_alfa;
  global serp_k;
  global serp_phi;

  %-- Copy the parameters to the global variables
  %-- alpha and phi are converted from degrees to radians
  serp_alfa=alfa*pi/180;
  serp_phi=phi*pi/180;
  serp_k=k;
  
  %-- Initialize the x,y vectors
  x = zeros(1,length(s));
  y = zeros(1,length(s));

  %-- Calculate the integrals
  for i=1:length(s)
    x(i)= quad(@Cos_serp,0,s(i));
    y(i)= quad(@Sin_serp,0,s(i));
  end


%----------------------------------------------------------------------------
%-- Function COS(serp(s))
%-- It calculates the cos of the winding angle at point s
%-- This function is defined with only one argument: the variable s. It 
%-- should be done like this in order to be integrated using the Quad() 
%-- octave function.
%----------------------------------------------------------------------------
function value=Cos_serp(s)
  global serp_alfa;
  global serp_k;
  global serp_phi;

  value = cos( serp_alfa*cos(2*pi*serp_k* s + serp_phi ));




%---------------------------------------------------------------------------
%-- Function SIN(serp(s))
%-- It calculates the sin of the winding angle at point s
%-- This function is defined with only one argument: the variable s. It 
%-- should be done like this in order to be integrated using the Quad() 
%-- octave function.
%---------------------------------------------------------------------------
function value=Sin_serp(s)
 global serp_alfa;
 global serp_k;
 global serp_phi;

 value = sin( serp_alfa*cos(2*pi*serp_k*s + serp_phi )); 



