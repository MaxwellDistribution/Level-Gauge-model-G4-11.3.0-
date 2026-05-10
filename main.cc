/////////////////////////////////////////////////////////
//                                                     //
//  Oct/2013  E. Nacher  -->  main.cc                  //
//  Practical work for the SWG2013 Workshop            //
//                                                     //
/////////////////////////////////////////////////////////

#include "G4RunManager.hh"
#include "G4UImanager.hh"
#include "G4UIterminal.hh"


#include "G4UItcsh.hh"


#include "DetectorConstruction.hh"
#include "PhysicsList.hh"
#include "PrimaryGeneratorAction.hh"
#include "RunAction.hh"
#include "EventAction.hh"
#include "SteppingAction.hh"


#include "G4VisExecutive.hh"



#include "G4UIExecutive.hh"


#include "Randomize.hh"
#include "globals.hh"

#include "G4ios.hh"
#include "fstream"
#include "iomanip"

using namespace std;	 

int main(int argc, char** argv)
{
	// construct the default run manager
	G4RunManager* runManager = new G4RunManager;
	
	// set mandatory initialization classes
	runManager->SetUserInitialization(new DetectorConstruction);
	runManager->SetUserInitialization(new PhysicsList);
	G4Random::HepRandom::setTheEngine(new CLHEP::RanecuEngine);
	//G4long seed = 5;
    CLHEP::HepRandom::setTheSeed(5);
   // CLHEP::HepRandom::showEngineStatus();
		
	// set aditional user action classes
	RunAction* run = new RunAction;
	runManager->SetUserAction(run);
	
	EventAction* event = new EventAction(run);
	runManager->SetUserAction(event);
	
	SteppingAction* step = new SteppingAction(event);
	runManager->SetUserAction(step);
	
  runManager->SetUserAction(new PrimaryGeneratorAction);
	
  // Initialize visualization
  G4VisManager* visManager = new G4VisExecutive;
  // G4VisExecutive can take a verbosity argument - see /vis/verbose guidance.
  // G4VisManager* visManager = new G4VisExecutive("Quiet");
  visManager->Initialize();

  // initialize G4 kernel
//  runManager->Initialize();
  runManager->Initialize();
  
  // set mandatory user action class

  // Get the pointer to the User Interface manager
  G4UImanager* UImanager = G4UImanager::GetUIpointer();

  if (argc!=1) {
    // batch mode
    G4String command = "/control/execute ";
    G4String fileName = argv[1];

    G4String n = "3000000";
    G4String l = "225";
    G4String seed = "57";
    G4String output_name = "data.root";

    if (argc >= 3) n = argv[2];
    if (argc >= 4) l = argv[3];
    if (argc >= 5) seed = argv[4];
    if (argc >= 6) output_name = argv[5];

    UImanager->ApplyCommand("/control/alias n " + n);
    UImanager->ApplyCommand("/control/alias l " + l);
    UImanager->ApplyCommand("/control/alias seed " + seed);
    UImanager->ApplyCommand("/control/alias output_name " + output_name);

    UImanager->ApplyCommand(command+fileName);
  }
  else {
    // interactive mode : define UI session

    G4UIExecutive* ui = new G4UIExecutive(argc, argv);
    UImanager->ApplyCommand("/control/execute init_vis.mac"); 
    ui->SessionStart();
    delete ui;
  }

  // Job termination
  // Free the store: user actions, physics_list and detector_description are
  // owned and deleted by the run manager, so they should not be deleted 
  // in the main() program !
  

//  delete visManager;

//  delete runManager;

  return 0;
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo.....

// /gps/particle gamma
// /gps/position -5.0 0.0 5.0 m
// /gps/direction 1.0 0.0 -0.5
// /gps/energy 100 keV
