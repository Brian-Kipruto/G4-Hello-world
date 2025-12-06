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

// --- Constructor ---
PrimaryGeneratorAction::PrimaryGeneratorAction()
: G4VUserPrimaryGeneratorAction(),
  fParticleGun(nullptr)
{
  G4int n_particle = 1;
  fParticleGun  = new G4ParticleGun(n_particle);

  // 1. Select Particle Type: Electron (e-)
  G4ParticleTable* particleTable = G4ParticleTable::GetParticleTable();
  G4String particleName;
  G4ParticleDefinition* particle
    = particleTable->FindParticle(particleName="e-");
    
  fParticleGun->SetParticleDefinition(particle);
  
  // 2. Energy: 10 MeV
  fParticleGun->SetParticleEnergy(100.0 * MeV);

  // 3. Direction: Along +Z axis
  fParticleGun->SetParticleMomentumDirection(G4ThreeVector(0.,0.,1.));

  // 4. Position: Start at -50 cm
  fParticleGun->SetParticlePosition(G4ThreeVector(0.,0.,-50.*cm));
}

// --- Destructor ---
PrimaryGeneratorAction::~PrimaryGeneratorAction()
{
  delete fParticleGun;
}

// --- GeneratePrimaries Method ---
void PrimaryGeneratorAction::GeneratePrimaries(G4Event* anEvent)
{
  fParticleGun->GeneratePrimaryVertex(anEvent);
}