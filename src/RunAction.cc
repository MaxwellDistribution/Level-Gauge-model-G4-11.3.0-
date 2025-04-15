///////////////////////////////////////////
//
// Oct/2015  Fabio -> RunAction.cc
//
///////////////////////////////////////////

#include "RunAction.hh"
//#include "Analysis.hh"

#include "globals.hh"

#include "G4RunManager.hh"
#include "G4UnitsTable.hh"
#include "G4SystemOfUnits.hh"

#include "PhotonContainer.hh"
#include "EventContainer.hh"
#include "RunMessenger.hh"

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

RunAction* RunAction::runAction = nullptr;

RunAction::RunAction() : G4UserRunAction()
{
	RunAction::runAction = this;

	RunMessenger* runMessenger = new RunMessenger(runAction);
}

RunAction::~RunAction()
{
	if(runMessenger)
	{
		delete runMessenger;
	}
}

void RunAction::BeginOfRunAction(const G4Run*)
{
	PhotonContainer* photonContainer = new PhotonContainer();
	EventContainer* eventContainer = new EventContainer();
	
	SetPhotonContainer(photonContainer);
	SetEventContainer(eventContainer);
	
	//inform the runManager to save random number seed
	G4RunManager::GetRunManager()->SetRandomNumberStore(true);

	//Histogram 2: electric bogaloo

	xmin = 0; // in keV
	xmax = 5e-2; // in keV
	binsize = 5e-4; // in keV

	//G4cout << GetFileName() << "FIRST HISTO" <<G4endl;
	nbins= (int)((xmax-xmin)/binsize);
	TH1D* histo_1 = new TH1D("histo1", "Edep in crystal", nbins, xmin, xmax);

	xmin = 0; // in штук
	xmax = 100; // in штук
	binsize = 1; // in штук

	//G4cout << GetFileName() << "SECOND HISTO" <<G4endl;
	nbins= (int)((xmax-xmin)/binsize);
	TH1D* histo_2 = new TH1D("histo2", "Number of absorbed photons", nbins, xmin, xmax);

	xmin = 0; // in штук
	xmax = 400; // in штук
	binsize = 1; // in штук

	//G4cout << GetFileName() << "SECOND HISTO" <<G4endl;
	nbins= (int)((xmax-xmin)/binsize);
	TH1D* histo_3 = new TH1D("histo3", "Number of generated photons", nbins, xmin, xmax);

	SetHistoScint(histo_1);
	SetHistoDet(histo_2);
	SetHistoGen(histo_3);

	//Growing trees

	TTree *tree_1 = new TTree("tree1", "Event tree");

	/*eventContainer->event = 0;
	eventContainer->x = 0.0;
	eventContainer->y = 0.0;
	eventContainer->z = 0.0;
	//eventContainer->particleName = "";
	eventContainer->particlePDG = 0;
	eventContainer->energy = 0.0;*/

	tree_1->Branch("event", &(GetEventContainer()->event));
	tree_1->Branch("x", &(GetEventContainer()->x));
	tree_1->Branch("y", &(GetEventContainer()->y));
	tree_1->Branch("z", &(GetEventContainer()->z));
	tree_1->Branch("particleName", &(GetEventContainer()->particleName));
	tree_1->Branch("particlePDG", &(GetEventContainer()->particlePDG));
	tree_1->Branch("energy", &(GetEventContainer()->energy));

	TTree *tree_2 = new TTree("tree2", "Photon tree");

	//Edeposited = photonContainer->EnergyDeposited;
	//Nphotons = photonContainer->NumberOfPhotons;

	tree_2->Branch("Edeposited", &(GetPhotonContainer()->EnergyDeposited));
	tree_2->Branch("NphotonsGen", &(GetPhotonContainer()->NumberOfGeneratedPhotons));
	tree_2->Branch("NphotonsReg", &(GetPhotonContainer()->NumberOfRegisteredPhotons));


	SetEventTree(tree_1);
	SetPhotonTree(tree_2);

	// Open an output file
	//
	ifstream myfile;
	G4String a;
    myfile.open("data/number.txt");
    myfile >> a;
    cout << a;
    myfile.close();

	//fileName = "data/Edep";
	//fileName+=a;
	//fileName+=".root";
	//G4cout << GetFileName() << " ------ AAAAAAAAAAAAAAAAAAAAAAAAAAAAAA" <<G4endl;

	TFile *file = new TFile(GetFileName(), "RECREATE");
	SetFile(file);
	//analysisManager->OpenFile(fileName);
}

void RunAction::EndOfRunAction(const G4Run*)
{
	GetHistoScint()->Write();
	GetHistoDet()->Write();
	GetHistoGen()->Write();

	GetEventTree()->Write();
	GetPhotonTree()->Write();

	GetFile()->Write();
	GetFile()->Close();
}

/*TTree* RunAction::GetTree1() const {
    return tree1;
}

Tree* RunAction::GetTree2() const {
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


