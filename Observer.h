#ifndef OBSERVER_H
#define OBSERVER_H
#include <iostream>

class Subject; // Forward declaration

class Observer{
  public:
    // Update observer according to some subject
    virtual void notify(const Subject& whoNotified) = 0;
    virtual ~Observer();
};

#endif