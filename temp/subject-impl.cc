module subject;
import <vector>;
import observer;

void Subject::attach(Observer *o){ observers.emplace_back(o);}

void Subject::detach(Observer *o){
  for(auto it = observers.begin(); it != observers.end();){
    if(*it == o){it = observers.erase(it);} 
    else{++it;}
  }
}

void Subject::notifyObservers(){for (Observer *o : observers) o->notify();}
