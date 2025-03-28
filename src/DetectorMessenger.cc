#include "DetectorMessenger.hh"
#include "DetectorConstruction.hh"

DetectorMessenger::DetectorMessenger(DetectorConstruction* detector): G4UImessenger(), fDetectorConstruction(detector)
{
  fDirectory = new G4UIdirectory("/oil/");
  fDirectory->SetGuidance("Oil level control");

  fOilLevelCmd = new G4UIcmdWithADoubleAndUnit("/oil/level", this);
  fOilLevelCmd->SetGuidance("Set oil level, cm");
  fOilLevelCmd->SetDefaultValue(1.0);
  fOilLevelCmd->SetDefaultUnit("cm");
  fOilLevelCmd->AvailableForStates(G4State_PreInit,G4State_Idle);

 fDirectory_Foam = new G4UIdirectory("/foam/");
  fDirectory_Foam->SetGuidance("Foam level control");

  fFoamLevelCmd = new G4UIcmdWithADoubleAndUnit("/foam/level", this);
  fFoamLevelCmd->SetGuidance("Set foam level, cm");
  fFoamLevelCmd->SetDefaultValue(1.0);
  fFoamLevelCmd->SetDefaultUnit("cm");
  fFoamLevelCmd->AvailableForStates(G4State_PreInit,G4State_Idle);

}

DetectorMessenger::~DetectorMessenger()
{
  delete fOilLevelCmd;
  delete fDirectory;

  delete fFoamLevelCmd;
  delete fDirectory_Foam;
}

void DetectorMessenger::SetNewValue(G4UIcommand* cmd, G4String val)
{
  if (cmd == fOilLevelCmd) 
  {
    fDetectorConstruction->SetOilLevel(fOilLevelCmd->GetNewDoubleValue(val));
  }

  if (cmd == fFoamLevelCmd) 
  {
    fDetectorConstruction->SetFoamLevel(fFoamLevelCmd->GetNewDoubleValue(val));
  }
}
