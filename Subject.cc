#include "Subject.h"
#include <algorithm>
#include <vector>
#include "Observer.h"

using namespace std;

void Subject::attach(Observer& o){
  auto it = find(observers.begin(), observers.end(), &o);
  if(it == observers.end()) // Only attach if o is not in observers already
    observers.push_back(&o);
}

void Subject::detach(Observer& o){
  observers.erase(remove(observers.begin(), observers.end(), &o), observers.end());
}

void Subject::notifyObservers(){
  for(auto i: observers){
    i->notify(*this);
  }
}

Subject::~Subject() = default;