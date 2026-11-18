#ifndef SUBJECT_H
#define SUBJECT_H
#include <vector>
#include <iostream>
#include "Observer.h"

class Subject{
    std::vector<Observer*> observers;
  public:
    void attach(Observer* o);
    void detach(Observer* o);
    void notifyObservers();
    virtual ~Subject() = 0;
};

#endif