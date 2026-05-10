#include "PhysicsList.hh"

#include "G4EmStandardPhysics.hh"
#include "G4OpticalPhysics.hh"
#include "G4OpticalParameters.hh"

#include "G4RadioactiveDecayPhysics.hh"
#include "G4DecayPhysics.hh"

#include "G4ParticleTypes.hh"

#include "G4SystemOfUnits.hh"


PhysicsList::PhysicsList() : G4VModularPhysicsList()
{
	// default cut value  (0.1 mm)
	defaultCutValue = 0.1*mm;

	// EM Physics
	RegisterPhysics(new G4EmStandardPhysics());

	// Decay Physics
	G4RadioactiveDecayPhysics* radioactiveDecay = new G4RadioactiveDecayPhysics();
	RegisterPhysics(radioactiveDecay);

	G4DecayPhysics* decay = new G4DecayPhysics();
	RegisterPhysics(decay);

	// Optical Physics
	G4OpticalPhysics* opticalPhysics = new G4OpticalPhysics();
	RegisterPhysics(opticalPhysics);
}


PhysicsList::~PhysicsList() {}

void PhysicsList::SetCuts(){

	SetCutsWithDefault();
}

/*
/gps/particle gamma
/gps/pos/type Point
/gps/pos/centre 5.0 0.0 0.0 m
/gps/direction -1.0 0.0 0.0

/gps/hist/type energy
/gps/hist/point 35.5 0.113
/gps/hist/point 31.0 0.255
/gps/hist/point 27.5 0.048

#/gps/hist/type energy
#/gps/hist/point 0.035 0.113
#/gps/hist/point 0.031 0.255
#/gps/hist/point 0.027 0.048

#/gps/hist/point 0.0355 0.113
#/gps/hist/point 0.0310 0.255
#/gps/hist/point 0.0275 0.048
*/
