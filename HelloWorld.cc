#include "G4RunManagerFactory.hh"
#include "G4UImanager.hh"
#include "G4UIExecutive.hh" 
#include "G4VisExecutive.hh"

#include "DetectorConstruction.hh"
#include "ActionInitialization.hh"
#include "FTFP_BERT.hh"

int main(int argc, char** argv)
{
  //Detecting INTERACTIVE MODE
  // basically thos part checks If no arguments are provided (just ./HelloWorld), we assume Interactive Mode.
  G4UIExecutive* ui = nullptr;
  if (argc == 1) {
    ui = new G4UIExecutive(argc, argv);
  }

  //Creating RUN MANAGER (SERIAL MODE)
  // We explicitly ask for SerialOnly to ensure we get ONE csv file.Before I had multiple csvs cause of multi threadung
  auto* runManager = G4RunManagerFactory::CreateRunManager(G4RunManagerType::SerialOnly);

  //INITIALIZATION
  runManager->SetUserInitialization(new DetectorConstruction);
  runManager->SetUserInitialization(new FTFP_BERT);
  runManager->SetUserInitialization(new ActionInitialization);
  
  runManager->Initialize();

  //VISUALIZATION MANAGER
  G4VisManager* visManager = new G4VisExecutive;
  visManager->Initialize();

  //PROCESS COMMANDS
  G4UImanager* UImanager = G4UImanager::GetUIpointer();

  if (ui) {
    // --- INTERACTIVE MODE ---
    UImanager->ApplyCommand("/control/execute vis.mac");
    ui->SessionStart();
    
    delete ui;
  }
  else {
    // --- BATCH MODE ---
    G4String command = "/control/execute ";
    G4String fileName = argv[1];
    UImanager->ApplyCommand(command + fileName);
  }

  //CLEANUP
  delete visManager;
  delete runManager;
  return 0;
}