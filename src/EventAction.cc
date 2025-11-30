#include "EventAction.hh"
#include "G4Event.hh"
#include "G4SDManager.hh"
#include "G4HCofThisEvent.hh"
#include "G4THitsMap.hh"
#include "G4AnalysisManager.hh"
#include "G4SystemOfUnits.hh"

EventAction::EventAction()
: G4UserEventAction(),
  fEdepHCID(-1) // Initialize to -1 (meaning "not found yet")
{}

EventAction::~EventAction()
{}

void EventAction::EndOfEventAction(const G4Event* event)
{
  // 1. Find the Collection ID (only if we haven't found it yet)
  if (fEdepHCID == -1) {
    // We look for the name we gave it in DetectorConstruction: 
    // Name of MFD ("DetectorMFD") + / + Name of Scorer ("EnergyDep")
    fEdepHCID = G4SDManager::GetSDMpointer()->GetCollectionID("DetectorMFD/EnergyDep");
  }

  // 2. Get the "Hits Collection of This Event" (HCE)
  G4HCofThisEvent* hce = event->GetHCofThisEvent();
  if (!hce) return; // Safety check: if no hits collection, stop here.

  // 3. Get the specific Hits Map for our Energy Scorer
  // We have to "cast" it to the right type (G4THitsMap<G4double>).
  auto* hitsMap = static_cast<G4THitsMap<G4double>*>(hce->GetHC(fEdepHCID));

  // 4. Sum up the energy
  // The map contains all hits. For a simple box, there's usually just one entry,
  // but to be safe, we loop through the map.
  G4double totalEdep = 0.0;
  
  // 'map' is the internal C++ map. We iterate over it.
  for (auto pair : *(hitsMap->GetMap())) {
    G4double energy = *(pair.second); // Get the energy value
    totalEdep += energy;
  }

  // 5. Fill the CSV
  // If we have energy (or even if it's 0), write it to the file.
  auto analysisManager = G4AnalysisManager::Instance();
  
  // Fill Column 0 (Energy_MeV)
  // We convert to MeV to be sure of the units.
  analysisManager->FillNtupleDColumn(0, totalEdep / MeV);
  
  // Finish the row (like pressing "Enter" in Excel)
  analysisManager->AddNtupleRow();
}