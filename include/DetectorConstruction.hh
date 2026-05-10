
#ifndef DetectorConstruction_h
#define DetectorConstruction_h 1

#include "G4VUserDetectorConstruction.hh"
#include "G4VSensitiveDetector.hh"
#include "G4SystemOfUnits.hh"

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

     void SetWaterLevel(G4double);
     void SetWaterDensity(G4double);
     void SetMeltLevel(G4double);

     G4double GetWaterLevel() const {return fWaterLevel;}
     G4double GetWaterDensity() const {return fWaterDensity;}
     G4double GetMeltLevel() const {return fMeltLevel;}

     /*void SetWaterLevel(G4double val)
     {
         fWaterLevel = val;
         G4RunManager::GetRunManager()->GeometryHasBeenModified();
     }
     G4double GetWaterLevel() {return fWaterLevel;}

     void SetWaterDensity(G4double val)
     {
         fWaterDensity = val;
         G4RunManager::GetRunManager()->PhysicsHasBeenModified();
     }
     G4double GetWaterDensity() {return fWaterDensity;}*/

  private:

    DetectorMessenger *fDetectorMessenger;
    G4double fWaterLevel;
    G4double fWaterDensity;
    G4double fMeltLevel;
};

#endif

