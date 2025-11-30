// This is the implementation. I t has logic for the methods we declared in the .hh file

#include "DetectorConstruction.hh"

#include "G4NistManager.hh"// getting predefined materials
#include "G4Box.hh" //creating our box shape
#include "G4LogicalVolume.hh" //linking solids with materials
#include "G4PVPlacement.hh" //placing volumes inside other volumes
#include "G4SystemOfUnits.hh" //fo r units like meV etc
#include "G4VisAttributes.hh" //colors visibility & stuff
#include "G4Colour.hh"
#include "G4SDManager.hh" //manages all sensitive detectors
#include "G4MultiFunctionalDetector.hh" // A generic SD for holding scores
#include "G4VPrimitiveScorer.hh" //base class for our scorer
#include "G4PSEnergyDeposit.hh" // specific scoerer we want for deposited energy

//---Constructor---
DetectorConstruction::DetectorConstruction():G4VUserDetectorConstruction(),fDetectorLV
(nullptr) //pointers are always initiallized as null pointers
{
//we call the Define Material function in the constructor so that the materials
//are ready to be used by the construct() method
DefineMaterials();
}

//---Destructor---
DetectorConstruction::~DetectorConstruction()
{
    //nothing to delete, G4 manages deletion of volumes, materials etc automatically
}

//---Defining the materials using the DefineMaterials method---

void DetectorConstruction::DefineMaterials(){
     //G4Nist Manager to the rescue. instead of having to define materials from scrath,
     //it acts like a factory that provides pre-defined materials based on
     // the NIST (National institute of Standards & Technology) db

    G4NistManager* nist = G4NistManager::Instance();

    //we just build the materials once and G4Material::GetMaterial will find them later.
    nist->FindOrBuildMaterial("G4_WATER");
    nist->FindOrBuildMaterial ("G4_AIR");
}

//---The construct method---
G4VPhysicalVolume*DetectorConstruction::Construct(){

    //This is the method in which we will define all our Geometry. 
    //It has to return a pointer to the "world"physical volume
    //First we get the materials we defined above

    G4Material* air =G4Material::GetMaterial("G4_AIR");
    G4Material* lead =G4Material::GetMaterial("G4_Pb");

    //adding a simple error check
    if(!air || !lead){
                 G4Exception("DetectorConstruction::Construct", "MyCode0001", FatalException, 
                "Required materials G4_AIR or G4_Pb not found.");
    }


//---Defining the world volume---
//this is where everything will live. 
//the geometry is built in 3 steps, solid->logical->physical
//.1 the solid: Note that G4Box takes arguments as halveds the total box sizes
G4double world_hx = 1.0*m;
G4double world_hy = 1.0*m;
G4double world_zx = 1.0*m;

G4Box*solidWorld = new G4Box ("solidworld",//name
                              world_hx, //half legnth in x
                              world_hy, //half length in y
                              world_hx); //half length in z

//2. The logical volume: It links the solid to a material.

G4LogicalVolume*logicworld = new G4LogicalVolume(solidWorld, //its solid
                                                 air, //its material
                                                 "LogicWorld"); //its name  

//3. The Physical volume: this places the logical volume in the simulation
//Note: the world volume is the only volume with no mother volume. it houses daughter volumes though.

G4VPhysicalVolume*physicalWorld = new G4PVPlacement (
    0,                           // no rotation
    G4ThreeVector(0,0,0),        //start at the centre of the world
    logicworld,                  // its logical volume
    "physicalWorld",             // its physical volume
    0,                          // its mother volume (0 =world)
    false,                      // No boolean operations
    0);                         //copy number


//----Dfining the shield volume----

G4double shield_hx = 0.5 *50.0 *cm;
G4double shield_hy = 0.5 * 50.0 *cm;
G4double shield_hz = 0.5*10*cm;
G4Box*solidShield = new G4Box (
    "solidShield",//name
    shield_hx,
    shield_hy,
    shield_hz);

G4LogicalVolume* shieldLogic = new G4LogicalVolume(
    solidShield,
    lead,
    "shieldLogic");

//placing shield inside the world
new G4PVPlacement (
    0,
    G4ThreeVector(0,0,0),
    shieldLogic, //its logicsl volume
    "physicalShield", //its name
    logicworld, // the shield has its mother volume in the logic world
    false,
    0
);


//----Defining the detector volume----

G4double detector_hx = 0.5 * 50.0*cm;
G4double detector_hy = 0.5 * 50.0*cm;
G4double detector_hz = 0.5 * 10.0*cm;
G4ThreeVector DetectorPos = G4ThreeVector(0,0,20 *cm);

G4Box*solidDetector = new G4Box (
    "solidDetector",
    detector_hx,
    detector_hy,
    detector_hz);

//for the detectors Logical volume, we assign the private member variable we created in the .hh
//file. "fDetectorLV" so that the sensitive detector can find it later.

fDetectorLV = new G4LogicalVolume(
    solidDetector,
    air, //just an air gap for scoring
    "DetectorLogic");

new G4PVPlacement(
    0, //no rotation
    DetectorPos, // position relative to mother
    fDetectorLV, //its logical volume
    "PhysicalDetector", //its name
    logicworld, //its mother volume
    false, //No boolean operations
    0);



//-----Visualization attributes----
//Note that visualization is often optional, you can always choose to run in Batch mode where
//performance is critical

logicworld->SetVisAttributes(G4VisAttributes::GetInvisible());//first, we make world invisible

// Giving the shield a color
G4VisAttributes* shieldVisAttribute = new G4VisAttributes(G4Colour(0.5,0.5,0.5,0.8));

shieldVisAttribute->SetForceSolid(true); //make it look solid
shieldLogic->SetVisAttributes(shieldVisAttribute);

//giving the detector a coloc
G4VisAttributes* detectorVisAttribute = new G4VisAttributes(G4Colour(0.0,1.0,1.0,0.3));
detectorVisAttribute->SetForceSolid(true);
fDetectorLV->SetVisAttributes (detectorVisAttribute);

return physicalWorld; // you always return the physical world volume.

}

//-----ConstruxtSDandField Method-----

void DetectorConstruction::ConstructSDandField(){
    //its in this method that we make our "Detector" volume sensitive
    //1. we first create the mfd a generic SD that acts as a container for scorers
   G4MultiFunctionalDetector* mfd = new G4MultiFunctionalDetector("DetectorMFD");

   //2. We then register the mfd  with the G4SDManager to make it "official" to the resst of G4
   G4SDManager::GetSDMpointer()->AddNewDetector(mfd);

   //3. Then we create the specific primitive scorer. In my case  I want to score
   //the total energy deposited
   G4VPrimitiveScorer* energyDepScorer = new G4PSEnergyDeposit("EnergyDep");

   //4. Then we register this scorer with our mfd
   mfd->RegisterPrimitive(energyDepScorer);

   //5. We then attach the MFD to the logical volume we want to score in.
   //in this case its the detector logical volume "fDetectorLV" that I saved in construct()

   SetSensitiveDetector(fDetectorLV,mfd);

   // you can also always use the detectors name but the pointer is safer
   //SetSensitiveDetector(DetectorLogic,mfd);
}



