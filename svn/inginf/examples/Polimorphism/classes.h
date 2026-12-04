#ifndef CLASSES_H
#define CLASSES_H

#include <iostream>
#include <stdio.h>

class Base
{
public:
	 Base(){;}
	 virtual void say_hello();
};


class Descendant1 : public Base{
public:
	 Descendant1(){;}
	 void say_hello();
};

class Descendant2 : public Base{
public:
	 Descendant2(){;}
	 void say_hello();
};

class ShyDescendant : public Base{
public:
	 ShyDescendant(){;}
};

#endif // CLASSES_H
