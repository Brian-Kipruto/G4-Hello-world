#include "ActionInitialization.hh"
#include "PrimaryGeneratorAction.hh" //we need the generator here
#include "RunAction.hh"
#include "EventAction.hh"

//---Constructor----

ActionInitialization::ActionInitialization():G4VUserActionInitialization(){
    
}

//---Destructor---
ActionInitialization::~ActionInitialization(){

}

void ActionInitialization::Build()const{
    //theres another pointer here
    //we create an instance for the PrimaryGeneratorAction
    //we then pass the pointer to SetUserAction.
    //G4 will take ownership of this pointer and delete it later.
    SetUserAction(new PrimaryGeneratorAction);
    SetUserAction (new RunAction);
    SetUserAction (new EventAction);
}

/*This method is for the "Master" thread (manages global files)
 IMPORTANT: For CSV writing in Multithreaded mode, the Master 
 needs a RunAction too, to manage the merging of files (if supported)
 or general setup.*/
 
void ActionInitialization::BuildForMaster() const
{
  SetUserAction(new RunAction);
}