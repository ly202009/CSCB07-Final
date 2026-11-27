#ifndef SUBJECT_H
#define SUBJECT_H
#include <vector>
class Observer; // Forward declaration

class Subject{
    std::vector<Observer*> observers;
    
  public:
    // add o to observers if o is not in observers
    void attach(Observer& o);

    // remove o from observers if o is in observers
    void detach(Observer& o);

    // run notify(*this) with each Observer o in observers
    void notifyObservers();

    // destructor
    virtual ~Subject() = 0;
};

#endif