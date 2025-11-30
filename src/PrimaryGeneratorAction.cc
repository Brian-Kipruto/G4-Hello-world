#include "PrimaryGeneratorAction.hh"

#include "G4LogicalVolumeStore.hh"
#include "G4LogicalVolume.hh"
#include "G4Box.hh"
#include "G4RunManager.hh"
#include "G4ParticleGun.hh"
#include "G4ParticleTable.hh"
#include "G4ParticleDefinition.hh"
#include "G4SystemOfUnits.hh"
#include "Randomize.hh"

//----As usual first our constructor----

PrimaryGeneratorAction::PrimaryGeneratorAction():G4VUserPrimaryGeneratorAction(),
fParticleGun(nullptr)//remember, we always initialize pointers as nullptr(safe)
{
    //Here we have another pointer "new"
    //The new keyword tells the compiler to allocate memory for a G4ParticleGun
    //object on the heap. It returns the address of that new memory block.
    //that address is then stored in our creaated pointer fParticleGun.

    G4int n_particle = 1;
    fParticleGun = new G4ParticleGun(n_particle);

    //1. now we select the particle type wwe want
    //we ask G4ParticleTable to find the definition of "gamma"
    //G4ParticleTable::G4ParticleTable::GetParticleTable(); returns a pointerto the global table

    G4ParticleTable*partTable = G4ParticleTable::GetParticleTable(); //partTable is a pointer to the G4ParticleTable object
    G4String partName;
    G4ParticleDefinition* particle = partTable->FindParticle(partName="gamma"); //particle is a pointer to the G4ParticleDefinition object
    
    // We have another pointer in the next line (->) the arrow operator
    //since fParticleGun is a pointer(an address), we cant use the dot(.)
    //to call methods. we have to use the arroe
    //"fParticleGun->Set---"means, go to the address stored in fParticleGun,
    //access the object there, and call its set function
    fParticleGun->SetParticleDefinition(particle);

    fParticleGun->SetParticleEnergy(10.0*MeV);//just setting particle energy

    fParticleGun->SetParticleMomentumDirection(G4ThreeVector(0,0,1));//direction along Z axis

    fParticleGun->SetParticlePosition(G4ThreeVector(0,0,-50*cm));//position set at -50cm on the z axis
}

//----The Destructor----
PrimaryGeneratorAction::~PrimaryGeneratorAction(){
    //we used the new "Keyword" to create the particle gun, we have to clean it up
    //the delete keyword/pointer comes into play
    //"delete" goes to the address that is stored in fParticleGun and frees that memory
    //if this is not done, that memory stays occupied forever and we have a memory leak

    delete fParticleGun;
}


//---Generating the primaries---
/*We had this public method in .hh. Its called at the beginning of every event.
"Event" is a pointer to the empty event object G4 just created.
We tell our gun to generate the vertex(position/momentum) and attach it
to the event pointed to by "Event"*/

void PrimaryGeneratorAction::GeneratePrimaries(G4Event*Event){
    fParticleGun->GeneratePrimaryVertex(Event);
}
