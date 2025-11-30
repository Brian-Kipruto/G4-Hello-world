#include "G4RunManagerFactory.hh"
#include "G4UImanager.hh"

#include "DetectorConstruction.hh"
#include "ActionInitialization.hh"

#include "FTFP_BERT.hh" // <--- pre packaged physics list hence no need for physics.cc and .hh for this project

int main(int argc, char**argv){
    // --- A. Create the Run Manager ---
  // G4RunManagerFactory will check if your computer supports Multithreading.
  // It returns a pointer to the appropriate manager.
  auto* runManager = G4RunManagerFactory::CreateRunManager();

  // --- B. Detector Construction ---
  // We instantiate your class and pass the pointer to the Run Manager.
  runManager->SetUserInitialization(new DetectorConstruction);

  // --- C. Physics List ---
  // We instantiate the reference list directly. No custom class needed!
  auto* physicsList = new FTFP_BERT;
  runManager->SetUserInitialization(physicsList);

  // --- D. Action Initialization ---
  // This sets up the PrimaryGenerator (your gun).
  runManager->SetUserInitialization(new ActionInitialization);

  // --- E. Initialize the Kernel ---
  // This constructs the particles, physics tables, and geometry.
  runManager->Initialize();

  // --- F. Get the UI Manager ---
  // This pointer allows us to send string commands to GEANT4, just like
  // typing in the terminal.
  G4UImanager* UImanager = G4UImanager::GetUIpointer();

  // --- G. Run the Simulation ---
  // We commanded 1000 events in your proposal.
  // BeamOn starts the run.
  UImanager->ApplyCommand("/run/beamOn 1000");

  // --- H. Cleanup ---
  // Deleting the runManager deletes all the other classes we passed to it
  // (Detector, Physics, Actions).
  delete runManager;

  return 0;
}