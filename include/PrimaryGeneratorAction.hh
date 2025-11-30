#ifndef PrimaryGeneratorAction_h
#define PrimaryGeneratorAction_h 1

#include "G4VUserPrimaryGeneratorAction.hh"
#include "G4ParticleGun.hh"
#include "globals.hh"

class G4Event;

class PrimaryGeneratorAction : public G4VUserPrimaryGeneratorAction{
     public:
     PrimaryGeneratorAction();
     virtual ~PrimaryGeneratorAction();

     //below is the main method that will be called by G4  every time it wants
     //to start a new event

     virtual void GeneratePrimaries(G4Event*);

     private: 
     //Here we have a pointer, been having some trouble grasping pointers
     //here we declare a "fParticleGun" pointer. the (*) means that this variable is a pointer
     //At the moment, fParticlegun" doesnt hold any real object, just the space for the memory address
     //It points to nothing until we assign it in the .cc file

     G4ParticleGun* fParticleGun;
};

#endif