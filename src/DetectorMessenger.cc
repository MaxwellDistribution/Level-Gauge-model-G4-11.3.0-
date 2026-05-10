#include "DetectorMessenger.hh"
#include "DetectorConstruction.hh"
#include "G4UIcmdWithADoubleAndUnit.hh"

DetectorMessenger::DetectorMessenger(DetectorConstruction* detector): G4UImessenger(), fDetectorConstruction(detector)
{
  fDirectory_water = new G4UIdirectory("/water/");
  fDirectory_water->SetGuidance("Water level and density control");

  fWaterLevelCmd = new G4UIcmdWithADoubleAndUnit("/water/level", this);
  fWaterLevelCmd->SetGuidance("Set water level, mm (max = 0.0, min = 150.1)");
  fWaterLevelCmd->SetParameterName("Water level", true, true);
  fWaterLevelCmd->SetDefaultValue(75.0);
  fWaterLevelCmd->SetDefaultUnit("mm");
  fWaterLevelCmd->AvailableForStates(G4State_PreInit,G4State_Idle);

  //fDirectory_density = new G4UIdirectory("//");
  //fDirectory_density->SetGuidance("Foam level control");

  fWaterDensityCmd = new G4UIcmdWithADoubleAndUnit("/water/density", this);
  fWaterDensityCmd->SetGuidance("Set water density, g/cm3");
  fWaterDensityCmd->SetParameterName("Water density", true, true);
  fWaterDensityCmd->SetDefaultValue(1.0);
  fWaterDensityCmd->SetDefaultUnit("g/cm3");
  fWaterDensityCmd->AvailableForStates(G4State_PreInit,G4State_Idle);
  

  fDirectory_melt = new G4UIdirectory("/melt/");
  fDirectory_melt->SetGuidance("Melt introduction control");

  fMeltLevelCmd = new G4UIcmdWithADoubleAndUnit("/melt/level", this);
  fMeltLevelCmd->SetGuidance("Set melt level, mm (max = 0.0, min = 600)");
  fMeltLevelCmd->SetParameterName("Melt level", true, true);
  fMeltLevelCmd->SetDefaultValue(300.0);
  fMeltLevelCmd->SetDefaultUnit("mm");
  fMeltLevelCmd->AvailableForStates(G4State_PreInit,G4State_Idle);
}

DetectorMessenger::~DetectorMessenger()
{
  delete fWaterLevelCmd;
  delete fWaterDensityCmd;
  delete fDirectory_water;

  delete fMeltLevelCmd;
  delete fDirectory_melt;

  //delete fDirectory_density;
}

void DetectorMessenger::SetNewValue(G4UIcommand* cmd, G4String val)
{
  if (cmd == fWaterLevelCmd)
  {
    fDetectorConstruction->SetWaterLevel(fWaterLevelCmd->GetNewDoubleValue(val)); 
  }

  if (cmd == fWaterDensityCmd)
  {
    fDetectorConstruction->SetWaterDensity(fWaterDensityCmd->GetNewDoubleValue(val));
  }

  if (cmd == fMeltLevelCmd)
  {
    fDetectorConstruction->SetMeltLevel(fMeltLevelCmd->GetNewDoubleValue(val));
  }
}

/*G4String DetectorMessenger::GetCurrentValue(G4UIcommand* cmd)
{
  G4String value;

  if (cmd == fWaterLevelCmd) 
  {
    value = fWaterLevelCmd->ConvertToString(fDetectorConstruction->GetWaterLevel(), "mm");
  }

  if (cmd == fWaterDensityCmd) 
  {
    value = fWaterDensityCmd->ConvertToString(fDetectorConstruction->GetWaterDensity(), "g/cm3");
  }

  return value;
}*/
