
#ifndef EventAction_h
#define EventAction_h 1

#include <fstream>
#include "RunAction.hh"

#include "TFile.h"
#include "TTree.h"
#include "TH1D.h"

#include "G4UserEventAction.hh"
#include "globals.hh"

using namespace std;


class G4Event;
class RunAction;

class EventAction : public G4UserEventAction
{

  public:
    EventAction(RunAction* runAct);
    ~EventAction();

  public:
    void BeginOfEventAction(const G4Event*);
    void EndOfEventAction(const G4Event*);

  public:
    //RunAction* runAction;

    void accumulateEnergy(G4double);

    G4int nAbsPhotonsGen;
    G4int nAbsPhotonsReg;
    //G4double     totEnergyDep;
    G4double absTime;
    //G4double     totEnergyDepCathod;
    G4double EdepInCrystal;

    G4double k_primary;
};

#endif
