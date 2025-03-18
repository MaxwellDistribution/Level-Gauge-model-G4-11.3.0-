
#ifndef SteppingAction_h
#define SteppingAction_h 1

#include "G4UserSteppingAction.hh"

#include "RunAction.hh"
#include "EventAction.hh"

class EventAction;
class RunAction;

class SteppingAction : public G4UserSteppingAction
{
  public:
    SteppingAction(EventAction* evAct);
    ~SteppingAction();

    void UserSteppingAction(const G4Step*);

  public:
    EventAction* eventAction;
    RunAction* runAction;

};

#endif
