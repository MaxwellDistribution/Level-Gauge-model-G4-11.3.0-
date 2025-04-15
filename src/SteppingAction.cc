/////////////////////////////////////////////////////////////////////////
//
//
//
// This class collects information at three different levels:
// 1 - Energy deposited in the sensitive volume (LaBr3 crystal)
// 2 - Number of photons absorbed by the photocathode (or just generated!)
// 3 - Time at which each photon is absorbed
//
// This information is passed to the Event Action Class via
// the eventAction pointer
//
/////////////////////////////////////////////////////////////////////////

#include "SteppingAction.hh"
#include "EventAction.hh"
#include "Analysis.hh"
#include "G4SteppingManager.hh"

#include "EventContainer.hh"

#include "G4RunManager.hh"

#include "globals.hh"

#include "fstream"
#include "iomanip"

using namespace std;

SteppingAction::SteppingAction(EventAction* EvAct) : eventAction(EvAct)
{ }

SteppingAction::~SteppingAction()
{ }

void SteppingAction::UserSteppingAction(const G4Step* aStep)
{
	RunAction* runAction = RunAction::getInstance();
	EventContainer* eventContainer = runAction->GetEventContainer();

	const G4String currentPhysicalName
    = aStep->GetPreStepPoint()->GetPhysicalVolume()->GetName();
    //cout << currentPhysicalName <<endl;
	G4ThreeVector posPhoton = aStep->GetPreStepPoint()->GetPosition();

	G4int evt = G4RunManager::GetRunManager()->GetCurrentEvent()->GetEventID();

    const G4String particleName
	= aStep->GetTrack()->GetDefinition()->GetParticleName();

	 const G4int particlePDG
	= aStep->GetTrack()->GetDefinition()->GetPDGEncoding();

	G4double EdepStep = aStep->GetTotalEnergyDeposit();

	/*if (eventAction->runAction == nullptr) 
	{
		G4Exception("SteppingAction::UserSteppingAction", "IHBSAKJDNVKIJNSAJHDB", FatalException, "runAction is not initialized!"); 
	}*/
    
	eventContainer->event = evt;
	eventContainer->x = posPhoton[0];
	eventContainer->y = posPhoton[1];
	eventContainer->z = posPhoton[2];
	eventContainer->particleName = particleName;
	eventContainer->particlePDG = particlePDG;
	eventContainer->energy = EdepStep;

	runAction->GetEventTree()->Fill();

	const G4ProcessType ProcessType = aStep->GetPostStepPoint()->GetProcessDefinedStep()->GetProcessType();

	if (currentPhysicalName == "Crystal")
	{
		if (EdepStep > 0.)
		{
			eventAction->EdepInCrystal = eventAction->EdepInCrystal + EdepStep;
		}

		if (particleName == "opticalphoton" && ProcessType == 3)
		{
			eventAction->nAbsPhotonsGen++;
		}
	}

	/*const G4ProcessType ProcessType = aStep->GetPostStepPoint()->GetProcessDefinedStep()->GetProcessType();
	const G4String volumeName = aStep->GetPreStepPoint()->GetPhysicalVolume()->GetName();

	if (volumeName == "Crystal")
	{
		if (particleName == "opticalphoton" && ProcessType == 3)
		{
			eventAction->nAbsPhotonsGen++;
		}
	}*/


	// check if the photon is absorbed in the sensitive volume
	if (currentPhysicalName == "SiPM" /*|| currentPhysicalName == "SiPM2"*/ 
		|| currentPhysicalName == "SiPM3" /*|| currentPhysicalName == "SiPM4"*/ 
		|| currentPhysicalName == "SiPM5" /*|| currentPhysicalName == "SiPM6"*/)
	{
		const G4String ProcessName = aStep->GetPostStepPoint()->GetProcessDefinedStep()->GetProcessName();
		//if (ProcessName == "OpAbsorption"){
		if (particleName == "opticalphoton")
		{
			eventAction->nAbsPhotonsReg++;
		}
		//}
	}
}


/*void SteppingAction::UserSteppingAction(const G4Step* aStep)
{
	const G4String currentPhysicalName
    = aStep->GetPreStepPoint()->GetPhysicalVolume()->GetName();
    //cout << currentPhysicalName <<endl;
	G4ThreeVector posPhoton = aStep->GetPreStepPoint()->GetPosition();

	G4int evt = G4RunManager::GetRunManager()->GetCurrentEvent()->GetEventID();

    G4AnalysisManager *man = G4AnalysisManager::Instance();
    const G4String particleName
	= aStep->GetTrack()->GetDefinition()->GetParticleName();

	 const G4int particlePDG
	= aStep->GetTrack()->GetDefinition()->GetPDGEncoding();

	G4double EdepStep = aStep->GetTotalEnergyDeposit();
    man->FillNtupleIColumn(1, 0, evt);
    man->FillNtupleDColumn(1, 1, posPhoton[0]);
    man->FillNtupleDColumn(1, 2, posPhoton[1]);
    man->FillNtupleDColumn(1, 3, posPhoton[2]);
    man->FillNtupleSColumn(1, 4, particleName);
    man->FillNtupleIColumn(1, 5, particlePDG);
    man->FillNtupleDColumn(1, 6, EdepStep);
    man->AddNtupleRow(1);



	if (currentPhysicalName == "Crystal"){



		if (EdepStep > 0.) eventAction->EdepInCrystal = eventAction->EdepInCrystal + EdepStep;


	}

	// check if the photon is absorbed in the sensitive volume
	if (currentPhysicalName == "SiPM"/* || currentPhysicalName == "SiPM2"||currentPhysicalName == "SiPM3" || currentPhysicalName == "SiPM4"*/ /*|| currentPhysicalName == "SiPM5" || currentPhysicalName == "SiPM6"*//*){
		const G4String ProcessName = aStep -> GetPostStepPoint() -> GetProcessDefinedStep() -> GetProcessName();
		//if (ProcessName == "OpAbsorption"){
		if (particleName == "opticalphoton"){
			eventAction->nAbsPhotons++;
			}
		//}
	}
}*/
