///////////////////////////////////////////
//
// Oct/2015  Fabio -> RunAction.cc
//
///////////////////////////////////////////

#include "RunAction.hh"
#include "Analysis.hh"

#include "globals.hh"

#include "G4RunManager.hh"
#include "G4UnitsTable.hh"
#include "G4SystemOfUnits.hh"

#include "G4Run.hh"
#include "G4ios.hh"

#include "TFile.h"
#include "TTree.h"
#include "TH1D.h"

#include <iomanip>
#include <sstream>
#include <utility>
#include <iostream>
#include <cstring>
#include <string>
#include <fstream>
RunAction::RunAction() : G4UserRunAction()
{
	//Histogram 2: electric bogaloo

	xmin = 0; // in keV
	xmax = 2e3; // in keV
	binsize = 1; // in keV
	nbins= (int)((xmax-xmin)/binsize);
	histo1 = new TH1D("histo1", "Edep in crystal", nbins, xmin, xmax);

	xmin = 0; // in штук
	xmax = 1e3; // in штук
	binsize = 1; // in штук
	nbins= (int)((xmax-xmin)/binsize);
	histo2 = new TH1D("histo2", "Number of absorbed photons", nbins, xmin, xmax);

	//Growing trees

	TTree *tree1 = new TTree("tree1", "Event tree");

	event = 0;
	x = 0.0;
	y = 0.0;
	z = 0.0;
	//particleName = "";
	particlePDG = 0;
	energy = 0.0;

	tree1->Branch("event", &event);
	tree1->Branch("x", &x);
	tree1->Branch("y", &y);
	tree1->Branch("z", &z);
	//tree1->Branch("particleName", &particleName);
	tree1->Branch("particlePDG", &particlePDG);
	tree1->Branch("energy", &energy);

	TTree *tree2 = new TTree("tree2", "Photon tree");

	Edeposited = 0.0;
	Nphotons = 0;

	tree2->Branch("Edeposited", &Edeposited);
	tree2->Branch("Nphotons", &Nphotons);
}

RunAction::~RunAction()
{
}

void RunAction::BeginOfRunAction(const G4Run*)
{
	//inform the runManager to save random number seed
	G4RunManager::GetRunManager()->SetRandomNumberStore(true);

	

	// Open an output file
	//
	ifstream myfile;
	G4String a;
    myfile.open("data/number.txt");
    myfile >> a;
    cout << a;
    myfile.close();

	G4String fileName = "data/Edep";
	fileName+=a;
	fileName+=".root";

	TFile *file = new TFile(fileName, "RECREATE");
	//analysisManager->OpenFile(fileName);
}

void RunAction::EndOfRunAction(const G4Run*)
{
	histo1->Write();
	histo2->Write();

	tree1->Write();
	tree2->Write();

	file->Write();
	file->Close();
}

/*TTree* RunAction::GetTree1() const {
    return tree1;
}

TTree* RunAction::GetTree2() const {
    return tree2;
}

TH1D* RunAction::GetHisto1() const {
    return histo1;
}

TH1D* RunAction::GetHisto2() const {
    return histo2;
}*/


/*RunAction::RunAction() : G4UserRunAction()
{
	  // Create analysis manager
	  // The choice of analysis technology is done via selecting of a namespace
	  // in B4Analysis.hh
	  G4AnalysisManager* analysisManager = G4AnalysisManager::Instance();
	  G4cout << "Using " << analysisManager->GetType() << G4endl;

	  // Create directories
	  //analysisManager->SetHistoDirectoryName("histograms");
	  //analysisManager->SetNtupleDirectoryName("ntuple");
	  analysisManager->SetVerboseLevel(1);
	  analysisManager->SetFirstHistoId(0); // default is 0
	  analysisManager->SetFirstNtupleId(0); // default is 0

	  // Book histograms, ntuple
	  //

	  // Creating histograms

	  //  G4int CreateH1(const G4String& name, const G4String& title,
	  //                 G4int nbins, G4double xmin, G4double xmax,
	  //                 const G4String& unitName = "none",
	  //                 const G4String& fcnName = "none",
	  //                 const G4String& binSchemeName = "linear");

	  xmin = 0; // in keV
	  xmax = 2e3; // in keV
	  binsize = 1; // in keV
	  nbins= (int)((xmax-xmin)/binsize);
	  analysisManager->CreateH1("Histo1","Edep in Crystal", nbins, xmin*keV, xmax*keV);
//для генерации 90-100 была замена бинирования на 1!
	  xmin = 0; //
	  xmax = 1e3; //
	  binsize = 2; //
	  nbins= (int)(xmax-xmin)/binsize;
          analysisManager->CreateH1("Histo2","Absorbed Photons", nbins, xmin, xmax);

      // Here we need some units!
      /*xmin = 0; // in ns
	  xmax = 500; // in ns
	  binsize = 2; // in ns
	  nbins= (int)(xmax-xmin)/binsize;
          analysisManager->CreateH1("Histo3","Time of Absorption", nbins, xmin, xmax*ns);

      xmin = 0; // in keV
	  xmax = 12e3; // in keV
	  binsize = 2; // in keV
	  nbins= (int)((xmax-xmin)/binsize);
	  analysisManager->CreateH1("Histo4","Energy of Primary Particles", nbins, xmin*keV, xmax*keV);*/

	  // Creating ntuple
	  //
	  /*analysisManager->CreateNtuple("B4", "Edep and TrackL...");
	  analysisManager->CreateNtupleDColumn("Edep");
	  analysisManager->CreateNtupleDColumn("nAbsPhotons");

	  analysisManager->FinishNtuple(0);

	  analysisManager->CreateNtuple("Step", "Step");
	  analysisManager->CreateNtupleIColumn("event");
	  analysisManager->CreateNtupleDColumn("X");
	  analysisManager->CreateNtupleDColumn("Y");
	  analysisManager->CreateNtupleDColumn("Z");
	  analysisManager->CreateNtupleSColumn("particleName");
	  analysisManager->CreateNtupleIColumn("particlePDG");
	  analysisManager->CreateNtupleDColumn("Energy");

	  analysisManager->FinishNtuple(1);

}*/

/*RunAction::~RunAction()
{
	delete G4AnalysisManager::Instance();
}

void RunAction::BeginOfRunAction(const G4Run*)
{
	  //inform the runManager to save random number seed
	  G4RunManager::GetRunManager()->SetRandomNumberStore(true);

	  // Get analysis manager
	  G4AnalysisManager* analysisManager = G4AnalysisManager::Instance();

	  // Open an output file
	  //
	  ifstream myfile;
	  G4String a;
      myfile.open("data/number.txt");
      myfile >> a;
     // cout << a;
      myfile.close();
	  G4String fileName = "data/Edep_";
	  fileName+=a;
	  fileName+=".root";
	  analysisManager->OpenFile(fileName);
}

void RunAction::EndOfRunAction(const G4Run*)
{
	  // print histogram statistics
	  //
	  G4AnalysisManager* analysisManager = G4AnalysisManager::Instance();
	  if ( analysisManager->GetH1(1) ) {
	    G4cout << G4endl << " ----> print histograms statistic ";
	    if(isMaster) {
	      G4cout << "for the entire run " << G4endl << G4endl;
	    }
	    else {
	      G4cout << "for the local thread " << G4endl << G4endl;
	    }

	    G4cout << G4endl << " EAbs : mean = "
	       << analysisManager->GetH1(1)->mean()
	       << " rms = "
	       << analysisManager->GetH1(1)->rms() << G4endl;

	  }

	  // save histograms & ntuple
	  //
	  analysisManager->Write();
	  analysisManager->CloseFile();

}*/


