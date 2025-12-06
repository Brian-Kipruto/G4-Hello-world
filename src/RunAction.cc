#include "RunAction.hh"
#include "G4AnalysisManager.hh"
#include "G4Run.hh"

RunAction::RunAction():G4UserRunAction(){
    // 1. Get the Analysis Manager instance
  // This is a "Singleton" (like a global variable manager).
  auto analysisManager = G4AnalysisManager::Instance();
  
  // 2. Configure it to write CSV files
  // (It can also do ROOT, XML, etc. just by changing this)
  analysisManager->SetDefaultFileType("csv");
  analysisManager->SetVerboseLevel(1);
  
  // 3. Set the file name (GEANT4 will add .csv automatically)
  analysisManager->SetFileName("Phase1_Data");

  // 4. Create the "Ntuple" (This is physics-speak for "Table")
  analysisManager->CreateNtuple("Scoring", "Energy Deposits");
  
  // 5. Create Columns
  // We only need one column for now: Energy
  analysisManager->CreateNtupleDColumn("Energy_MeV"); // This is coliumn 0 the "D" here means Double (decimal number)
  analysisManager->CreateNtupleDColumn("Flux_per_cm2"); //This is column 1
  
  // 6. Finish the setup
  analysisManager->FinishNtuple();
}

RunAction::~RunAction()
{
  // Cleaning up memory is good practice
  delete G4AnalysisManager::Instance();
}

void RunAction::BeginOfRunAction(const G4Run*)
{
  // Get the manager again
  auto analysisManager = G4AnalysisManager::Instance();

  // Open the file!
  // This creates "Phase1_Data.csv" in your build folder.
  analysisManager->OpenFile();
}

void RunAction::EndOfRunAction(const G4Run*)
{
  auto analysisManager = G4AnalysisManager::Instance();

  // Save the data and close the file.
  // If you forget this, your CSV file will be empty!
  analysisManager->Write();
  analysisManager->CloseFile();
}
