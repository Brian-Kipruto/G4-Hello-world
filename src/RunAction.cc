#include "RunAction.hh"
#include "G4AnalysisManager.hh"
#include "G4Run.hh"

RunAction::RunAction():G4UserRunAction(){
    //Analysis Manager instance

  auto analysisManager = G4AnalysisManager::Instance();
  
  //Configuring to write CSV files
  analysisManager->SetDefaultFileType("csv");
  analysisManager->SetVerboseLevel(1);
  
  analysisManager->SetFileName("Phase1_Data");

 
  analysisManager->CreateNtuple("Scoring", "Energy Deposits");
  
  //Columns

  analysisManager->CreateNtupleDColumn("Energy_MeV"); // This is coliumn 0 the "D" here means Double (decimal number)
  analysisManager->CreateNtupleDColumn("Flux_per_cm2"); //This is column 1
  
  // setup finish
  analysisManager->FinishNtuple();
}

RunAction::~RunAction()
{
  delete G4AnalysisManager::Instance();
}

void RunAction::BeginOfRunAction(const G4Run*)
{
  
  auto analysisManager = G4AnalysisManager::Instance();

  // Opening the file!
  
  analysisManager->OpenFile();
}

void RunAction::EndOfRunAction(const G4Run*)
{
  auto analysisManager = G4AnalysisManager::Instance();

  // Saving the data and closing the file.
  analysisManager->Write();
  analysisManager->CloseFile();
}
