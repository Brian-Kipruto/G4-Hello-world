#include "EventAction.hh"
#include "G4Event.hh"
#include "G4SDManager.hh"
#include "G4HCofThisEvent.hh"
#include "G4THitsMap.hh"
#include "G4AnalysisManager.hh"
#include "G4SystemOfUnits.hh"

EventAction::EventAction()
: G4UserEventAction(),
  fEdepHCID(-1), // Initialize to -1 (meaning "not found yet")
  fFluxHCID(-1)
{}

EventAction::~EventAction()
{}

void EventAction::EndOfEventAction(const G4Event* event)
{
  // 1. Find Collection IDs
  if (fEdepHCID == -1) {
    fEdepHCID = G4SDManager::GetSDMpointer()->GetCollectionID("DetectorMFD/EnergyDep");
    fFluxHCID = G4SDManager::GetSDMpointer()->GetCollectionID("DetectorMFD/CellFlux"); // <--- NEW
  }

  // 2. Get Hits Collection
  G4HCofThisEvent* hce = event->GetHCofThisEvent();
  if (!hce) return;

  // 3. Get Hit Maps
  auto* edepMap = static_cast<G4THitsMap<G4double>*>(hce->GetHC(fEdepHCID));
  auto* fluxMap = static_cast<G4THitsMap<G4double>*>(hce->GetHC(fFluxHCID)); // <--- NEW

  // 4. Sum Energy
  G4double totalEdep = 0.0;
  for (auto pair : *(edepMap->GetMap())) {
    totalEdep += *(pair.second);
  }

  // 5. Sum Flux (NEW)
  G4double totalFlux = 0.0;
  for (auto pair : *(fluxMap->GetMap())) {
    totalFlux += *(pair.second);
  }

  // 6. Fill CSV
  auto analysisManager = G4AnalysisManager::Instance();
  analysisManager->FillNtupleDColumn(0, totalEdep / MeV);
  
  // For Flux, we divide by 1 cm^2 to normalize units, though the scorer does this logic internally based on volume
  analysisManager->FillNtupleDColumn(1, totalFlux / (1.0/cm2)); // <--- NEW
  
  analysisManager->AddNtupleRow();
}