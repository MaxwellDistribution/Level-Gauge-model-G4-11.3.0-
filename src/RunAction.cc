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
#include "TParameter.h"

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

	xmin = 0 * keV;
	xmax = 1500 * keV;
	binsize = 1 * keV;

	//G4cout << GetFileName() << "FIRST HISTO" <<G4endl;
	nbins= (int)((xmax-xmin)/binsize);
	TH1D* histo_1 = new TH1D("histo1", "Edep in crystal", nbins, xmin, xmax);

	xmin = 0; // in штук
	xmax = 2500; // in штук // Change this to fit collection rate
	binsize = 2; // in штук

	//G4cout << GetFileName() << "SECOND HISTO" <<G4endl;
	nbins= (int)((xmax-xmin)/binsize);
	TH1D* histo_2 = new TH1D("histo2", "Number of absorbed photons", nbins, xmin, xmax);

	xmin = 0; // in штук
	xmax = 80000; // in штук
	binsize = 20; // in штук

	//G4cout << GetFileName() << "THIRD HISTO" <<G4endl;
	nbins= (int)((xmax-xmin)/binsize);
	TH1D* histo_3 = new TH1D("histo3", "Number of generated photons", nbins, xmin, xmax);

	SetHistoScint(histo_1);
	SetHistoDet(histo_2);
	SetHistoGen(histo_3);

	//Growing trees

	// Disable event tree fill in stepping to save memory if debugging is not needed

	TTree *tree_1 = new TTree("tree1", "Event tree");

	tree_1->Branch("event", &(GetEventContainer()->event));
	tree_1->Branch("x", &(GetEventContainer()->x));
	tree_1->Branch("y", &(GetEventContainer()->y));
	tree_1->Branch("z", &(GetEventContainer()->z));
	tree_1->Branch("particleName", &(GetEventContainer()->particleName));
	tree_1->Branch("particlePDG", &(GetEventContainer()->particlePDG));
	tree_1->Branch("energy", &(GetEventContainer()->energy));

	// Spectral tree

	TTree *tree_2 = new TTree("tree2", "Photon tree");

	tree_2->Branch("Edeposited", &(GetPhotonContainer()->EnergyDeposited));
	tree_2->Branch("NphotonsGen", &(GetPhotonContainer()->NumberOfGeneratedPhotons));
	tree_2->Branch("NphotonsReg", &(GetPhotonContainer()->NumberOfRegisteredPhotons));

	SetEventTree(tree_1);

	SetPhotonTree(tree_2);

	// Open an output file
	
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
	TParameter<int>* N = new TParameter<int>("NCapturedGamma", photonContainer->NumberOfCapturedGamma);

	GetHistoScint()->Write();
	GetHistoDet()->Write();
	GetHistoGen()->Write();

	GetEventTree()->Write();
	
	GetPhotonTree()->Write();

	//G4cout << photonContainer->NumberOfCapturedGamma << "\n\n";
	GetFile()->WriteObject(N, "Number of captured gamma");
	GetFile()->Write();
	GetFile()->Close();
}


