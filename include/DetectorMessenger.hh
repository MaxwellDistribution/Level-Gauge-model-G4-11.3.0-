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

    G4UIdirectory* fDirectory_water;
    G4UIcmdWithADoubleAndUnit* fWaterLevelCmd;
    G4UIcmdWithADoubleAndUnit* fWaterDensityCmd;

    G4UIdirectory* fDirectory_melt;
    G4UIcmdWithADoubleAndUnit* fMeltLevelCmd;

    //G4UIdirectory* fDirectory_density;
};

#endif
