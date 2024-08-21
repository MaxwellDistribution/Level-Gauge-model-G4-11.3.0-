
#ifndef DetectorConstruction_h
#define DetectorConstruction_h 1

#include "G4VUserDetectorConstruction.hh"
#include "G4VSensitiveDetector.hh"
#include "G4SystemOfUnits.hh"

#include "DetectorMessenger.hh"

#include "G4RunManager.hh"

class G4VPhysicalVolume;
class DetectorMessenger;

class DetectorConstruction : public G4VUserDetectorConstruction
{
  public:
    DetectorConstruction();
    ~DetectorConstruction();

     G4VPhysicalVolume* Construct();
     virtual DetectorMessenger* GetMessenger() {return fDetectorMessenger;}

     void SetOilLevel(G4double val)
     {
        fOilLevel = val;
        G4RunManager::GetRunManager()->GeometryHasBeenModified();
     }

     void SetFoamLevel(G4double val)
     {
        fFoamLevel = val;
        G4RunManager::GetRunManager()->GeometryHasBeenModified();
     }

  private:

    DetectorMessenger *fDetectorMessenger;
    G4double fOilLevel;
    G4double fFoamLevel;
};


#endif

