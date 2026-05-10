
#ifndef RunAction_h
#define RunAction_h 1

#include "G4UserRunAction.hh"
#include "globals.hh"

#include "EventContainer.hh"
#include "PhotonContainer.hh"
#include "RunMessenger.hh"

#include "TFile.h"
#include "TTree.h"
#include "TH1D.h"

#include <fstream>

using namespace std;

class G4Run;
class RunMessenger;

class RunAction : public G4UserRunAction
{
  public:
    RunAction();
    ~RunAction();

  public:

    static RunAction* runAction;

    static RunAction* getInstance()
    {
      if(runAction == nullptr) 
      {
        runAction = new RunAction;
      } 
      return runAction;
    }

    void BeginOfRunAction(const G4Run*);
    void EndOfRunAction(const G4Run*);

  public:
    void SetEventTree(TTree* tree1) {eventTree = tree1;}
    TTree *GetEventTree() const {return eventTree;}

    void SetPhotonTree(TTree* tree2) {photonTree = tree2;}
    TTree *GetPhotonTree() const {return photonTree;}

    void SetHistoScint(TH1D* histo1) {histoScint = histo1;}
    TH1D* GetHistoScint() const {return histoScint;}

    void SetHistoDet(TH1D* histo2) {histoDet = histo2;}
    TH1D* GetHistoDet() const {return histoDet;}

    void SetHistoGen(TH1D* histo3) {histoGen = histo3;}
    TH1D* GetHistoGen() const {return histoGen;}

    void SetFile(TFile* File) {file = File;}
    TFile* GetFile() const {return file;}

    //void SetNGamma(G4int* NGamma) {nGamma = NGamma;}
    //G4int* GetNGamma() {return nGamma;}

    void SetEventContainer(EventContainer* EC) {eventContainer = EC;}
    EventContainer* GetEventContainer() const {return eventContainer;}

    void SetPhotonContainer(PhotonContainer* PC) {photonContainer = PC;}
    PhotonContainer* GetPhotonContainer() const {return photonContainer;}

    void SetRunMessenger(RunMessenger* run1) {runMessenger = run1;}
    virtual RunMessenger* GetRunMessenger() {return runMessenger;}

    void SetFileName(G4String name) {fileName = name;}
    G4String GetFileName() {return fileName;}

  private:
    TTree* eventTree;
    TTree* photonTree;

    TH1D* histoScint;
    TH1D* histoDet;
    TH1D* histoGen;

    //G4int* nGamma;

    G4double xmin;
	  G4double xmax;
    G4double binsize;
    G4int nbins;

    TFile* file;

    RunMessenger* runMessenger;
    G4String fileName;

    EventContainer* eventContainer;
    PhotonContainer* photonContainer;
};

#endif