function T=RotxTrasy(q,l)

ca = cos(q);
sa = sin(q);

T=[1  0    0    0;
   0  ca -sa   l*ca;
   0  sa  ca   l*sa;
   0  0    0    1];
