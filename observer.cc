//===========================================
// Owner: Xiao Lu
// Purpose: Observer for desing pattern
//===========================================

export module observer;

export class Observer(){
    public:
        virtual void notify()=0;
        virtual ~Observer();
};

Observer::~Observer(){}
