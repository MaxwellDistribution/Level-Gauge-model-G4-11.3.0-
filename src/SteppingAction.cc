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
#include "G4OpBoundaryProcess.hh"

#include "G4UnitsTable.hh"
#include "G4SystemOfUnits.hh"

#include "EventContainer.hh"
#include "PhotonContainer.hh"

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
	static G4ParticleDefinition* opticalphoton = G4OpticalPhoton::OpticalPhotonDefinition();

  	//Run* run = static_cast<Run*>(G4RunManager::GetRunManager()->GetNonConstCurrentRun());

	RunAction* runAction = RunAction::getInstance();
	EventContainer* eventContainer = runAction->GetEventContainer();
	PhotonContainer* photonContainer = runAction->GetPhotonContainer();

	const G4String currentPhysicalName
    = aStep->GetPreStepPoint()->GetPhysicalVolume()->GetName();
    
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

	// Disable event tree fill if debugging is not needed to save memory

	//runAction->GetEventTree()->Fill();

	const G4ProcessType ProcessType = aStep->GetPostStepPoint()->GetProcessDefinedStep()->GetProcessType();
	const G4String ProcessName = aStep->GetPostStepPoint()->GetProcessDefinedStep()->GetProcessName();
	const G4ThreeVector ParticleMomentumVector = aStep->GetPreStepPoint()->GetMomentumDirection();

	const G4Track *track = aStep->GetTrack();
	auto secTrack = aStep->GetSecondaryInCurrentStep();
	G4double secSize = (*secTrack).size();

	//
	// Gamma captured by detector body
	// aStep->GetPreStepPoint()->GetStepStatus() == fGeomBoundary &&

	if (aStep->GetPostStepPoint()->GetPhysicalVolume() != nullptr)
	{
		if(particleName == "gamma" && ParticleMomentumVector[2] > 0 && 
			currentPhysicalName != "Detector face" && posPhoton[2] <= 100*mm &&
			aStep->GetPostStepPoint()->GetPhysicalVolume()->GetName() == "Detector face")
		{
			photonContainer->NumberOfCapturedGamma += 1;
		}
	}

	//
	// Energy deposited + photons generated
	//

	//G4cout << "process: " << ProcessName << ",  " << "volume: " << currentPhysicalName << ",  " 
	//<< "primary particle:  " << particleName <<endl;

	if (currentPhysicalName == "Crystal" && ProcessType == 2)
	{
		//G4cout << "process: " << ProcessName << ",  " << "volume: " << currentPhysicalName << ",  " 
		//<< "primary particle:  " << particleName <<endl;

		if (EdepStep > 0. && particleName == "e-")
		{
			eventAction->EdepInCrystal = eventAction->EdepInCrystal + EdepStep;

            // Loop through all secondaries

            for (int i=0; i<secSize; i++)
			{
                G4String secondaryName = (*secTrack)[i]->GetDefinition()->GetParticleName();

				//G4cout << "process: " << ProcessName << ",  " << "volume: " << currentPhysicalName << ",  " 
				//<< "primary particle:  " << particleName << ",  " << "secondary particle:  " << secondaryName <<endl;

                // Increment counter if secondary is an optical photon
                if (secondaryName=="opticalphoton")
				{
                    eventAction->nAbsPhotonsGen++;
                }
			}
		}
	}

	/*const G4ProcessType ProcessType = aStep->GetPostStepPoint()->GetProcessDefinedStep()->GetProcessType();
	const G4String volumeName = aStep->GetPreStepPoint()->GetPhysicalVolume()->GetName();

	if (volumeName == "Crystal")
	{
		if (particleName == "opticalphoton" && ProcessType == 2)
		{
			eventAction->nAbsPhotonsGen++;
		}
	}*/

	//
	// Photons registered by photomultipliers
	//

	//12 entries
	std::vector<G4double> BinBordersEnergy = {2.07*eV, 2.25*eV, 2.48*eV, 2.61*eV, 2.82*eV, 2.99*eV, 3.18*eV, 3.31*eV, 3.49*eV, 3.59*eV, 3.81*eV, 4.00*eV}; 

	//13 entries - 1 for underflow, 11 for bins, 1 for overflow (probably unnecessary and 11 is enough but regardless, 16 more bytes won't kill anything)
	std::vector<G4double> BinBordersWeight = {0.15, 0.18, 0.25, 0.32, 0.40, 0.40, 0.38, 0.35, 0.30, 0.28, 0.20, 0.08, 0.05};
	G4double EfficiencyRandValue = G4UniformRand();

	G4bool EfficiencyCheck = false;

	G4int i = 0;

	//
	// Need to fix the efficiency
	//

	// check if the photon is absorbed in the sensitive volume
	/*if (currentPhysicalName == "SiPM1" || currentPhysicalName == "SiPM2"
		|| currentPhysicalName == "SiPM3" || currentPhysicalName == "SiPM4"
		|| currentPhysicalName == "SiPM5" || currentPhysicalName == "SiPM6" 
		|| currentPhysicalName == "SiPM7" || currentPhysicalName == "SiPM8"
		|| currentPhysicalName == "SiPM9" || currentPhysicalName == "SiPM10")
	{
		//const G4String ProcessName = aStep->GetPostStepPoint()->GetProcessDefinedStep()->GetProcessName();
		//if (ProcessName == "OpAbsorption")
		if (ProcessName == "OpAbsorbtion")
		{
			if(particleName == "opticalphoton")
			{
				G4double OPphotonEnergy = aStep->GetPreStepPoint()->GetKineticEnergy();

				if(OPphotonEnergy < BinBordersEnergy[0])
				{
					if(EfficiencyRandValue < BinBordersWeight[0])
					{
						EfficiencyCheck = true;
					}
				}

				if(OPphotonEnergy > BinBordersEnergy[11])
				{
					if(EfficiencyRandValue < BinBordersWeight[12])
					{
						EfficiencyCheck = true;
					}
				}

				for(i = 0; i < 11; i++)
				{
					if(OPphotonEnergy > BinBordersEnergy[i] && OPphotonEnergy <= BinBordersEnergy[i+1] && EfficiencyRandValue < BinBordersWeight[i+1])
					{
						EfficiencyCheck = true;
					}
				}

				if (EfficiencyCheck == true && OPphotonEnergy < 6*eV)
				{
					eventAction->nAbsPhotonsReg++;
				}
				eventAction->nAbsPhotonsReg++;
			}
		}
	}*/

	// FINISH THE BOUNDARY SELECTION TO STATUS = ABSORBTION OR DETECTION

	G4StepStatus Status = aStep->GetPostStepPoint()->GetStepStatus();

	G4OpBoundaryProcess* OPProcess = nullptr;

	//G4OpBoundaryProcess* OPProcess;

	if (aStep->GetPostStepPoint()->GetPhysicalVolume() != nullptr)
	{
	
		G4String FutureVolumeName = aStep->GetPostStepPoint()->GetPhysicalVolume()->GetName();

		if (Status == fGeomBoundary && 
			(FutureVolumeName == "SiPM1" || FutureVolumeName == "SiPM2"
			|| FutureVolumeName == "SiPM3" || FutureVolumeName == "SiPM4"
			|| FutureVolumeName == "SiPM5" || FutureVolumeName == "SiPM6" 
			|| FutureVolumeName == "SiPM7" || FutureVolumeName == "SiPM8"
			|| FutureVolumeName == "SiPM9" || FutureVolumeName == "SiPM10"
			|| FutureVolumeName == "SiPM11" || FutureVolumeName == "SiPM12"
			|| FutureVolumeName == "SiPM13" || FutureVolumeName == "SiPM14"
			|| FutureVolumeName == "SiPM15" || FutureVolumeName == "SiPM16"
			/*|| FutureVolumeName == "SiPMSolid4" || FutureVolumeName == "SiPMSolid16"*/))
		{
			if (particleName == "opticalphoton")
			{
				G4OpBoundaryProcessStatus OPStatus = Undefined;

      			G4ProcessManager* OpManager = opticalphoton->GetProcessManager();
      			G4ProcessVector* postStepDoItVector = OpManager->GetPostStepProcessVector(typeDoIt);
				G4int n_proc = postStepDoItVector->entries();

				for (G4int i = 0; i < n_proc; ++i) 
				{
          			G4VProcess* currentProcess = (*postStepDoItVector)[i];

					auto opProc = dynamic_cast<G4OpBoundaryProcess*>(currentProcess);

					if (opProc) 
					{
						OPStatus = opProc->GetStatus();

						if(OPStatus == Detection)
						{
							eventAction->nAbsPhotonsReg++;
						}
					}
				}
			}
		}
	}
}


//eventAction->nAbsPhotonsReg++;
				/*if(ProcessName == "OpAbsorbtion")
				{
					G4double OPphotonEnergy = aStep->GetPreStepPoint()->GetKineticEnergy();

					if(OPphotonEnergy < BinBordersEnergy[0])
					{
						if(EfficiencyRandValue < BinBordersWeight[0])
						{
							EfficiencyCheck = true;
						}
					}

					if(OPphotonEnergy > BinBordersEnergy[11])
					{
						if(EfficiencyRandValue < BinBordersWeight[12])
						{
							EfficiencyCheck = true;
						}
					}

					for(i = 0; i < 11; i++)
					{
						if(OPphotonEnergy > BinBordersEnergy[i] && OPphotonEnergy <= BinBordersEnergy[i+1] && EfficiencyRandValue < BinBordersWeight[i+1])
						{
							EfficiencyCheck = true;
						}
					}

					if (EfficiencyCheck == true && OPphotonEnergy < 6*eV)
					{
						eventAction->nAbsPhotonsReg++;
					}
					//eventAction->nAbsPhotonsReg++;
				}*/