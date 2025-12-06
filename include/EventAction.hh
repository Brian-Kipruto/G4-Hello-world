// This class actually gets the data and will need to find the hits map we creaated in DetectorConstruction

#ifndef EventAction_h
#define EventAction_h 1

#include "G4UserEventAction.hh"
#include "globals.hh"

class EventAction: public G4UserEventAction{
    public:
    EventAction();
    virtual ~EventAction();

    virtual void EndOfEventAction(const G4Event* event); //called at end of every event

    private:
    // We need the ID number of our "EnergyDep" collection.
    // We'll look it up once and store it here to make things faster.Same for the flux ID. 
    G4int fEdepHCID;
    G4int fFluxHCID;
};

#endif