#include "RunMessenger.hh"
#include "RunAction.hh"

//RunAction* runAction = RunAction::getInstance();
//ValueContainer* valueContainer = runAction->GetValueContainer();

RunMessenger::RunMessenger(RunAction* run) : G4UImessenger(), runAction(run)
{
  rDirectory = new G4UIdirectory("/file/");
  rDirectory->SetGuidance("Set file parameters");

  fileName = new G4UIcmdWithAString("/file/name", this);
  fileName->SetGuidance("Set file name");
  fileName->SetParameterName("File name", true);
  fileName->SetDefaultValue("Run_results.root");
  fileName->AvailableForStates(G4State_PreInit,G4State_Idle,G4State_Init);
}

RunMessenger::~RunMessenger()
{
  delete fileName;
  delete rDirectory;
}

void RunMessenger::SetNewValue(G4UIcommand* command, G4String value)
{
  if (command == fileName) 
  {
    runAction->SetFileName(value);
  }
}

G4String RunMessenger::GetCurrentValue(G4UIcommand* command)
{
  G4String name;

  if (command == fileName)  
  {
    name = fileName->ConvertToString(runAction->GetFileName());
  }

  return name;
}