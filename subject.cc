//===========================================
// Owner: Xiao Lu
// Purpose: Subject for design pattern. Inherited by Board.
//===========================================

export module subject;
import <vector>;
import observer;

export class Subject{
    std::vector<Observer *> observers;
    public:
        void attach(Observer *o);
        void detach(Observer *o);
        void notifyObservers();
        virtual ~Subject()=0;
};

Subject::~Subject() {}
