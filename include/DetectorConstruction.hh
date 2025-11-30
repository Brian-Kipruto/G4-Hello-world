// This class will have 2 main jobs, 
// construct(): method will build the "stuff"-the materials(Pb, air)& geometry
//ConstructSDandField: this method will make the "stuff do sth".I will attach
// scorers and the G4MultiFunctionalDetctor to the Detector volume here.

#ifndef DetectorConstruction_h
#define DetectorConstruction_h

#include "G4VUserDetectorConstruction.hh" //main DC header we'll inherit from
#include "globals.hh"

//for tese 2 classes, we'll just use a pointer to them in the header
//no need to include the full .hh files. This will speed up compilation

class G4PhysicalVolume;
class G4LogicalVolume;

//The detector construction class is inherited from the G4VUserDetectorConstruction

class DetectorConstruction : public G4VUserDetectorConstruction{
    public: // remember that public methods are callable by other classes like the G4RunManager
        DetectorConstruction();
        virtual ~DetectorConstruction();

        //this is an example of polymorphism. G4VUser detector has a mandatory construct method
        //that we will have to override when defining our own construct method
        //in our child detector construction class.
        //G4RunManager will call this methodat the beginning of the sim to get the
        //complete "constructed geometry."
        //It returns a pointer to the world physical volume
        virtual G4VPhysicalVolume* Construct();
        virtual void ConstructSDandField();

    private: //private methods and variables are only for internal use
        
        void DefineMaterials(); // this is a helper function to keeep our construct() method clean
                                //materials will be defined in here


        // we have to access our detectors Logical volume in both
        //construct(where its created) and in ConstructSDandField (where we make it sensitive)
        //we do this using a private member variable. Its the easiest way to pass it.
        G4LogicalVolume* fDetectorLV; 
};


#endif