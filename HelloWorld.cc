#include "G4RunManagerFactory.hh"
#include "G4UImanager.hh"
#include "G4UIExecutive.hh" //this header file is needed for visualization
#include "G4VisExecutive.hh"//this one too

#include "DetectorConstruction.hh"
#include "ActionInitialization.hh"
#include "FTFP_BERT.hh"

int main(int argc, char** argv)
{
  // 1. DETECT INTERACTIVE MODE
  // If no arguments are provided (just ./HelloWorld), we assume Interactive Mode.
  G4UIExecutive* ui = nullptr;
  if (argc == 1) {
    ui = new G4UIExecutive(argc, argv);
  }

  // 2. CREATE RUN MANAGER (SERIAL MODE)
  // We explicitly ask for SerialOnly to ensure we get ONE csv file.
  auto* runManager = G4RunManagerFactory::CreateRunManager(G4RunManagerType::SerialOnly);

  // 3. INITIALIZATION (Same as before)
  runManager->SetUserInitialization(new DetectorConstruction);
  runManager->SetUserInitialization(new FTFP_BERT);
  runManager->SetUserInitialization(new ActionInitialization);
  
  runManager->Initialize();

  // 4. VISUALIZATION MANAGER
  // We create this *after* initialization.
  G4VisManager* visManager = new G4VisExecutive;
  visManager->Initialize();

  // 5. PROCESS COMMANDS
  G4UImanager* UImanager = G4UImanager::GetUIpointer();

  if (ui) {
    // --- INTERACTIVE MODE ---
    // If we are here, the user didn't provide arguments.
    // We execute a macro called "vis.mac" to set up the camera/colors.
    UImanager->ApplyCommand("/control/execute vis.mac");
    
    // Then we start the session (this opens the Qt window).
    ui->SessionStart();
    
    delete ui;
  }
  else {
    // --- BATCH MODE ---
    // If the user provided a macro (e.g., ./HelloWorld run.mac), we run it.
    G4String command = "/control/execute ";
    G4String fileName = argv[1];
    UImanager->ApplyCommand(command + fileName);
  }

  // 6. CLEANUP
  delete visManager;
  delete runManager;

  return 0;
}