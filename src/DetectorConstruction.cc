#include "DetectorConstruction.hh"

// GEOMETRY & MATERIAL HEADERS
#include "G4NistManager.hh"
#include "G4Box.hh"
#include "G4LogicalVolume.hh"
#include "G4PVPlacement.hh"
#include "G4SystemOfUnits.hh"
#include "G4VisAttributes.hh"
#include "G4Colour.hh"

// SCORING HEADERS
#include "G4SDManager.hh"
#include "G4MultiFunctionalDetector.hh"
#include "G4VPrimitiveScorer.hh"
#include "G4PSEnergyDeposit.hh"
#include "G4PSCellFlux.hh"

// --- Constructor ---
DetectorConstruction::DetectorConstruction()
: G4VUserDetectorConstruction(),
  fDetectorLV(nullptr)
{
}

// --- Destructor ---
DetectorConstruction::~DetectorConstruction()
{ 
}

// --- Construct Method ---
G4VPhysicalVolume* DetectorConstruction::Construct()
{
  // 1. Get Materials (The Robust Way)
  // We use FindOrBuildMaterial directly here. It finds them or creates them.
  // This PREVENTS the "Material not found" crash.
  G4NistManager* nist = G4NistManager::Instance();
  
  G4Material* air = nist->FindOrBuildMaterial("G4_AIR");
  G4Material* lead = nist->FindOrBuildMaterial("G4_Pb");
  G4Material* polyethylene = nist->FindOrBuildMaterial("G4_POLYETHYLENE"); 
  G4Material* aluminum = nist->FindOrBuildMaterial("G4_Al");

  // Safety check
  if (!air || !lead || !polyethylene || !aluminum) {
    G4Exception("DetectorConstruction", "001", FatalException, "Material not found in NIST DB!");
  }

  // 2. World Volume
  G4Box* solidWorld = new G4Box("SolidWorld", 1.0*m, 1.0*m, 1.0*m);
  G4LogicalVolume* logicWorld = new G4LogicalVolume(solidWorld, air, "LogicWorld");
  G4VPhysicalVolume* physWorld = 
    new G4PVPlacement(0, G4ThreeVector(), logicWorld, "PhysWorld", 0, false, 0);

  // 3. The Graded-Z Shield (3 Layers)
  // Structure: Polyethylene (Front) -> Lead (Middle) -> Aluminum (Back)
  
  G4double sizeXY = 25.0 * cm; // 50cm full width
  G4double thick1 = 3.0 * cm;  // PE
  G4double thick2 = 1.0 * cm;  // Pb
  G4double thick3 = 1.0 * cm;  // Al

  // -- Layer 1: Polyethylene --
  G4Box* solidLayer1 = new G4Box("SolidLayer1", sizeXY, sizeXY, 0.5 * thick1);
  G4LogicalVolume* logicLayer1 = new G4LogicalVolume(solidLayer1, polyethylene, "LogicLayer1");
  G4double posZ1 = 0.5 * thick1;
  new G4PVPlacement(0, G4ThreeVector(0,0,posZ1), logicLayer1, "PhysLayer1", logicWorld, false, 0);

  // -- Layer 2: Lead --
  G4Box* solidLayer2 = new G4Box("SolidLayer2", sizeXY, sizeXY, 0.5 * thick2);
  G4LogicalVolume* logicLayer2 = new G4LogicalVolume(solidLayer2, lead, "LogicLayer2");
  G4double posZ2 = thick1 + (0.5 * thick2);
  new G4PVPlacement(0, G4ThreeVector(0,0,posZ2), logicLayer2, "PhysLayer2", logicWorld, false, 0);

  // -- Layer 3: Aluminum --
  G4Box* solidLayer3 = new G4Box("SolidLayer3", sizeXY, sizeXY, 0.5 * thick3);
  G4LogicalVolume* logicLayer3 = new G4LogicalVolume(solidLayer3, aluminum, "LogicLayer3");
  G4double posZ3 = thick1 + thick2 + (0.5 * thick3);
  new G4PVPlacement(0, G4ThreeVector(0,0,posZ3), logicLayer3, "PhysLayer3", logicWorld, false, 0);

  // 4. The Detector
  // Positioned 5cm behind the shield
  G4double detectorThick = 1.0 * cm;
  G4Box* solidDetector = new G4Box("SolidDetector", sizeXY, sizeXY, 0.5 * detectorThick);
  
  fDetectorLV = new G4LogicalVolume(solidDetector, lead, "LogicDetector");

  G4double gap = 5.0 * cm;
  G4double posDetectorZ = (thick1 + thick2 + thick3) + gap + (0.5 * detectorThick);
  
  new G4PVPlacement(0, G4ThreeVector(0,0,posDetectorZ), fDetectorLV, "PhysDetector", logicWorld, false, 0);

  // 5. Vis Attributes
  logicWorld->SetVisAttributes(G4VisAttributes::GetInvisible());
  logicLayer1->SetVisAttributes(new G4VisAttributes(G4Colour::White())); // PE
  logicLayer2->SetVisAttributes(new G4VisAttributes(G4Colour::Brown()));  // Pb
  logicLayer3->SetVisAttributes(new G4VisAttributes(G4Colour::Cyan()));  // Al
  
  G4VisAttributes* detVis = new G4VisAttributes(G4Colour::Red());
  detVis->SetForceSolid(true);
  fDetectorLV->SetVisAttributes(detVis);

  return physWorld;
}

// --- ConstructSDandField Method ---
void DetectorConstruction::ConstructSDandField()
{
  G4MultiFunctionalDetector* mfd = new G4MultiFunctionalDetector("DetectorMFD");
  G4SDManager::GetSDMpointer()->AddNewDetector(mfd);
  G4VPrimitiveScorer* edepScorer = new G4PSEnergyDeposit("EnergyDep");
  G4VPrimitiveScorer* fluxScorer = new G4PSCellFlux("CellFlux");
  
  mfd->RegisterPrimitive(fluxScorer);
  mfd->RegisterPrimitive(edepScorer);

  SetSensitiveDetector(fDetectorLV, mfd);
}