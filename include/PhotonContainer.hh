#ifndef PhotonContainer_h
#define PhotonContainer_h 1

#include "fstream"
#include "globals.hh"

struct PhotonContainer
{
    G4int NumberOfCapturedGamma;
    double EnergyDeposited;
    int NumberOfGeneratedPhotons;
    int NumberOfRegisteredPhotons;
};


#endif
