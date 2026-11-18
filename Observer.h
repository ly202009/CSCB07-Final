#ifndef OBSERVER_H
#define OBSERVER_H
#include <iostream>

class Observer{
  public:
    virtual void notify(const Subject& whoNotified) = 0;
    void ~Observer();
};

#endif