
#ifndef RunAction_h
#define RunAction_h 1

#include "G4UserRunAction.hh"
//#include "globals.hh"

#include "TFile.h"
#include "TTree.h"
#include "TH1D.h"

#include <fstream>

using namespace std;

class G4Run;

class RunAction : public G4UserRunAction
{
  public:
    RunAction();
    ~RunAction();

  public:
    void BeginOfRunAction(const G4Run*);
    void EndOfRunAction(const G4Run*);

  TTree *GetTree1() const;
  TTree *GetTree2() const;
  TH1D *GetHisto1() const;
  TH1D *GetHisto2() const;
  
	G4double xmin;
	G4double xmax;
	G4int binsize;
	G4int nbins;

  G4int event;
	G4double x;
	G4double y;
	G4double z;
	//G4String particleName;
	G4double particlePDG;
	G4double energy;

  G4double Edeposited;
	G4int Nphotons;

  TH1D *histo1;
	TH1D *histo2;

  TTree *tree1;
  TTree *tree2;

  TFile *file;

};

#endif

