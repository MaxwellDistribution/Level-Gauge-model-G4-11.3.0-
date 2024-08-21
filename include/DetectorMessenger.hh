#ifndef DETECTOR_MESSENGER_HH
#define DETECTOR_MESSENGER_HH

#include "G4UImessenger.hh"
#include "G4UIdirectory.hh"
#include "G4UIcmdWithAnInteger.hh"
#include "G4UIcmdWithADouble.hh"
#include "G4UIcmdWithADoubleAndUnit.hh"

#include "DetectorConstruction.hh"

class DetectorConstruction;

class DetectorMessenger : public G4UImessenger
{
  public:
    DetectorMessenger(DetectorConstruction *detector);
    virtual ~DetectorMessenger();
    void SetNewValue(G4UIcommand*, G4String);

  private:

    DetectorConstruction* fDetectorConstruction;
    G4UIdirectory* fDirectory;
    G4UIcmdWithADoubleAndUnit* fOilLevelCmd;
    G4UIdirectory* fDirectory_Foam;
    G4UIcmdWithADoubleAndUnit* fFoamLevelCmd;

};

#endif
