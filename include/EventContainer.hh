#ifndef EventContainer_h
#define EventContainer_h 1

#include "fstream"
#include "globals.hh"

struct EventContainer
{
    G4int event;
    G4double x;
    G4double y;
    G4double z;
    std::string particleName;
    G4double particlePDG;
    G4double energy;
};

#endif