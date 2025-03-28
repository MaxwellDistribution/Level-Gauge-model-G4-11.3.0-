#ifndef RUN_MESSENGER_HH
#define RUN_MESSENGER_HH

#include "G4UImessenger.hh"
#include "G4UIdirectory.hh"
#include "G4UIcmdWithAString.hh"
#include "globals.hh"

#include "RunAction.hh"

class RunAction;

class RunMessenger : public G4UImessenger
{
    public:
        RunMessenger(RunAction* runAction);
        ~RunMessenger();

    public:
        void SetNewValue(G4UIcommand* command, G4String name);

        G4String GetCurrentValue(G4UIcommand* command);

    private:

    RunAction* runAction;

    G4UIdirectory* rDirectory;
    G4UIcmdWithAString* fileName;
};

#endif